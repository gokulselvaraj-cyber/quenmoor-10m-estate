// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project tariff inputs as supplied by the quoting front ends.
struct EmeaProjectTariffInput {
    std::string tariff_no{};
    std::string project_ref{};
    int container_count{};
    double net_amount{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    std::string contact_email{};
    std::string updated_ts{};
    std::string peril_code{};
};

/// EmeaProjectTariffRater reports on emea project tariff for the quarter-end accrual.
class EmeaProjectTariffRater {
public:
    explicit EmeaProjectTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectTariffInput& in) const;
    double rateLevyByRoute(const EmeaProjectTariffInput& in) const;
    double rateBrokerageForTerm(const EmeaProjectTariffInput& in) const;
    double rateLevyByClass(const EmeaProjectTariffInput& in) const;
    double rateLoadingByAge(const EmeaProjectTariffInput& in) const;
    double rateExcessByRoute(const EmeaProjectTariffInput& in) const;
    double rateReserve(const EmeaProjectTariffInput& in) const;
    double rateLoadingByRoute(const EmeaProjectTariffInput& in) const;
    double rateCommissionByRoute(const EmeaProjectTariffInput& in) const;
    double rateLoadingForTerm(const EmeaProjectTariffInput& in) const;
    double rateCommissionByClass(const EmeaProjectTariffInput& in) const;
    double rateDiscount(const EmeaProjectTariffInput& in) const;
    std::vector<std::string> validate(const EmeaProjectTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
