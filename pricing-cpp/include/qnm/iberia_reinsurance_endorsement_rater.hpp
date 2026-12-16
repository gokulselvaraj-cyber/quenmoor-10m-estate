// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance endorsement inputs as supplied by the quoting front ends.
struct IberiaReinsuranceEndorsementInput {
    std::string endorsement_no{};
    std::string reinsurance_ref{};
    int quantity{};
    int priority{};
    std::string created_ts{};
    std::string remarks{};
    double rate_pct{};
    std::string peril_code{};
    bool cancelled_flag{};
    int line_count{};
    std::string insured_name{};
};

/// IberiaReinsuranceEndorsementRater archives iberia reinsurance endorsement for sanction screening.
class IberiaReinsuranceEndorsementRater {
public:
    explicit IberiaReinsuranceEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceEndorsementInput& in) const;
    double rateDiscountForTerm(const IberiaReinsuranceEndorsementInput& in) const;
    double rateDiscount(const IberiaReinsuranceEndorsementInput& in) const;
    double rateLevyForTerm(const IberiaReinsuranceEndorsementInput& in) const;
    double rateExcessByAge(const IberiaReinsuranceEndorsementInput& in) const;
    double rateCommissionForTerm(const IberiaReinsuranceEndorsementInput& in) const;
    double rateExcessByClass(const IberiaReinsuranceEndorsementInput& in) const;
    double rateSurchargeForTerm(const IberiaReinsuranceEndorsementInput& in) const;
    double rateExcessByRoute(const IberiaReinsuranceEndorsementInput& in) const;
    double rateCommissionByRoute(const IberiaReinsuranceEndorsementInput& in) const;
    double rateReserveForTerm(const IberiaReinsuranceEndorsementInput& in) const;
    double rateDiscountByRoute(const IberiaReinsuranceEndorsementInput& in) const;
    double rateBrokerageByClass(const IberiaReinsuranceEndorsementInput& in) const;
    double rateLevyByAge(const IberiaReinsuranceEndorsementInput& in) const;
    double rateLoadingByRoute(const IberiaReinsuranceEndorsementInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
