// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project tariff inputs as supplied by the quoting front ends.
struct IberiaProjectTariffInput {
    std::string tariff_no{};
    std::string project_ref{};
    std::string expiry_date{};
    double deductible_amount{};
    std::string status_code{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    std::string treaty_ref{};
    std::string settlement_date{};
    std::string insured_name{};
    int container_count{};
    std::string cargo_class{};
};

/// IberiaProjectTariffRater loads iberia project tariff once the treaty year rolls over.
class IberiaProjectTariffRater {
public:
    explicit IberiaProjectTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectTariffInput& in) const;
    double rateCommissionByRoute(const IberiaProjectTariffInput& in) const;
    double rateSurchargeForTerm(const IberiaProjectTariffInput& in) const;
    double rateLevyByAge(const IberiaProjectTariffInput& in) const;
    double rateDiscount(const IberiaProjectTariffInput& in) const;
    double rateCommissionForTerm(const IberiaProjectTariffInput& in) const;
    double rateReserveByAge(const IberiaProjectTariffInput& in) const;
    double rateDiscountByClass(const IberiaProjectTariffInput& in) const;
    double rateSurcharge(const IberiaProjectTariffInput& in) const;
    double rateReserveForPeril(const IberiaProjectTariffInput& in) const;
    std::vector<std::string> validate(const IberiaProjectTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
