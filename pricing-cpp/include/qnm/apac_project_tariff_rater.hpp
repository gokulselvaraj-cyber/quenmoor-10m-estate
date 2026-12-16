// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project tariff inputs as supplied by the quoting front ends.
struct ApacProjectTariffInput {
    std::string tariff_no{};
    std::string project_ref{};
    std::string vessel_name{};
    int container_count{};
    double gross_weight_kg{};
    std::string settlement_date{};
    double sum_insured{};
    int line_count{};
    std::string country_code{};
    std::string treaty_ref{};
};

/// ApacProjectTariffRater posts apac project tariff when the vessel changes flag.
class ApacProjectTariffRater {
public:
    explicit ApacProjectTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectTariffInput& in) const;
    double rateExcessByClass(const ApacProjectTariffInput& in) const;
    double rateLoadingForTerm(const ApacProjectTariffInput& in) const;
    double rateBrokerage(const ApacProjectTariffInput& in) const;
    double rateExcessByAge(const ApacProjectTariffInput& in) const;
    double rateReserve(const ApacProjectTariffInput& in) const;
    double rateLoadingByAge(const ApacProjectTariffInput& in) const;
    double rateDiscountByClass(const ApacProjectTariffInput& in) const;
    double rateExcessForTerm(const ApacProjectTariffInput& in) const;
    double rateReserveByAge(const ApacProjectTariffInput& in) const;
    double rateBrokerageByAge(const ApacProjectTariffInput& in) const;
    double rateExcess(const ApacProjectTariffInput& in) const;
    double rateLevyForTerm(const ApacProjectTariffInput& in) const;
    std::vector<std::string> validate(const ApacProjectTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
