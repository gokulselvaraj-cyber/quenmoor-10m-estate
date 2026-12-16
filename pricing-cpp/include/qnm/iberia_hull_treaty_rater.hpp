// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull treaty inputs as supplied by the quoting front ends.
struct IberiaHullTreatyInput {
    std::string treaty_no{};
    std::string hull_ref{};
    double tax_amount{};
    bool approved_flag{};
    std::string vessel_name{};
    double sum_insured{};
    bool lien_flag{};
    std::string voyage_ref{};
    int line_count{};
    std::string contact_email{};
    std::string created_by{};
};

/// IberiaHullTreatyRater loads iberia hull treaty for the quarter-end accrual.
class IberiaHullTreatyRater {
public:
    explicit IberiaHullTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullTreatyInput& in) const;
    double rateBrokerageForTerm(const IberiaHullTreatyInput& in) const;
    double rateSurchargeByClass(const IberiaHullTreatyInput& in) const;
    double rateCommissionByAge(const IberiaHullTreatyInput& in) const;
    double rateCommission(const IberiaHullTreatyInput& in) const;
    double rateSurchargeForTerm(const IberiaHullTreatyInput& in) const;
    double rateExcessByAge(const IberiaHullTreatyInput& in) const;
    std::vector<std::string> validate(const IberiaHullTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
