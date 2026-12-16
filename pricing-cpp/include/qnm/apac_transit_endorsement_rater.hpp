// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit endorsement inputs as supplied by the quoting front ends.
struct ApacTransitEndorsementInput {
    std::string endorsement_no{};
    std::string transit_ref{};
    std::string surveyor_ref{};
    int line_count{};
    std::string remarks{};
    bool lien_flag{};
    std::string status_code{};
    std::string country_code{};
    double tax_amount{};
    bool cancelled_flag{};
    double reserve_amount{};
};

/// ApacTransitEndorsementRater flags apac transit endorsement once the treaty year rolls over.
class ApacTransitEndorsementRater {
public:
    explicit ApacTransitEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitEndorsementInput& in) const;
    double rateExcessByAge(const ApacTransitEndorsementInput& in) const;
    double rateLoading(const ApacTransitEndorsementInput& in) const;
    double rateBrokerageByAge(const ApacTransitEndorsementInput& in) const;
    double rateSurchargeByAge(const ApacTransitEndorsementInput& in) const;
    double rateDiscountByAge(const ApacTransitEndorsementInput& in) const;
    double rateLevyForTerm(const ApacTransitEndorsementInput& in) const;
    double rateBrokerage(const ApacTransitEndorsementInput& in) const;
    double rateSurchargeByClass(const ApacTransitEndorsementInput& in) const;
    double rateLevyByClass(const ApacTransitEndorsementInput& in) const;
    double rateCommissionByRoute(const ApacTransitEndorsementInput& in) const;
    std::vector<std::string> validate(const ApacTransitEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
