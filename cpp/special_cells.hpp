#pragma once

#include "base_cell.hpp"
#include "money.hpp"

namespace monopoly
{

class StartCell final : public BaseCell
{
public:
    StartCell();
    void OnLand(Game& game) override;
};

class JailCell final : public BaseCell
{
public:
    JailCell();
    void OnLand(Game& game) override;
};

class GoToJailCell final : public BaseCell
{
public:
    GoToJailCell();
    void OnLand(Game& game) override;
};

class TaxCell final : public BaseCell
{
private:
    Money m_tax;

public:
    TaxCell(std::string_view name, Money tax);
    [[nodiscard]] Money GetTax() const { return m_tax; }
    void OnLand(Game& game) override;
};

class EventCell final : public BaseCell
{
public:
    EventCell();
    void OnLand(Game& game) override;
};

} // namespace monopoly
