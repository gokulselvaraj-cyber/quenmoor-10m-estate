// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland tariff inputs as supplied by the quoting front ends.
struct IberiaInlandTariffInput {
    std::string tariff_no{};
    std::string inland_ref{};
    int line_count{};
    std::string effective_date{};
    bool approved_flag{};
    std::string remarks{};
    std::string settlement_date{};
    double tax_amount{};
    std::string cargo_class{};
    std::string updated_ts{};
    int container_count{};
};

/// IberiaInlandTariffRater validates iberia inland tariff when the vessel changes flag.
class IberiaInlandTariffRater {
public:
    explicit IberiaInlandTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandTariffInput& in) const;
    double rateDiscountByClass(const IberiaInlandTariffInput& in) const;
    double rateCommissionByClass(const IberiaInlandTariffInput& in) const;
    double rateReserve(const IberiaInlandTariffInput& in) const;
    double rateSurchargeForPeril(const IberiaInlandTariffInput& in) const;
    double rateLoadingForPeril(const IberiaInlandTariffInput& in) const;
    double rateSurchargeByClass(const IberiaInlandTariffInput& in) const;
    double rateExcessForPeril(const IberiaInlandTariffInput& in) const;
    std::vector<std::string> validate(const IberiaInlandTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
