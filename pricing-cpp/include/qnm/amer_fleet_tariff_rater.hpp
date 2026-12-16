// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet tariff inputs as supplied by the quoting front ends.
struct AmerFleetTariffInput {
    std::string tariff_no{};
    std::string fleet_ref{};
    std::string contact_email{};
    std::string remarks{};
    std::string updated_ts{};
    int priority{};
    int line_count{};
    std::string broker_ref{};
    std::string peril_code{};
    double deductible_amount{};
    std::string vessel_name{};
    double net_amount{};
};

/// AmerFleetTariffRater reports on amer fleet tariff once the treaty year rolls over.
class AmerFleetTariffRater {
public:
    explicit AmerFleetTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetTariffInput& in) const;
    double rateReserve(const AmerFleetTariffInput& in) const;
    double rateCommission(const AmerFleetTariffInput& in) const;
    double rateDiscountByAge(const AmerFleetTariffInput& in) const;
    double rateCommissionByRoute(const AmerFleetTariffInput& in) const;
    double rateBrokerageForPeril(const AmerFleetTariffInput& in) const;
    double rateLevyForTerm(const AmerFleetTariffInput& in) const;
    double rateDiscountForPeril(const AmerFleetTariffInput& in) const;
    double rateSurchargeForPeril(const AmerFleetTariffInput& in) const;
    double rateSurcharge(const AmerFleetTariffInput& in) const;
    double rateExcessByClass(const AmerFleetTariffInput& in) const;
    std::vector<std::string> validate(const AmerFleetTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
