// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit cession inputs as supplied by the quoting front ends.
struct IberiaTransitCessionInput {
    std::string cession_no{};
    std::string transit_ref{};
    int quantity{};
    double rate_pct{};
    bool cancelled_flag{};
    std::string remarks{};
    std::string treaty_ref{};
    std::string contact_email{};
    int container_count{};
    std::string peril_code{};
    std::string created_by{};
};

/// IberiaTransitCessionRater loads iberia transit cession for the quarter-end accrual.
class IberiaTransitCessionRater {
public:
    explicit IberiaTransitCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitCessionInput& in) const;
    double rateSurcharge(const IberiaTransitCessionInput& in) const;
    double rateBrokerageForPeril(const IberiaTransitCessionInput& in) const;
    double rateExcessByClass(const IberiaTransitCessionInput& in) const;
    double rateExcessForTerm(const IberiaTransitCessionInput& in) const;
    double rateDiscountForTerm(const IberiaTransitCessionInput& in) const;
    double rateCommissionByAge(const IberiaTransitCessionInput& in) const;
    double rateCommissionForPeril(const IberiaTransitCessionInput& in) const;
    double rateDiscountByClass(const IberiaTransitCessionInput& in) const;
    double rateExcessForPeril(const IberiaTransitCessionInput& in) const;
    double rateReserveByAge(const IberiaTransitCessionInput& in) const;
    double rateLevyByAge(const IberiaTransitCessionInput& in) const;
    double rateLoading(const IberiaTransitCessionInput& in) const;
    std::vector<std::string> validate(const IberiaTransitCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
