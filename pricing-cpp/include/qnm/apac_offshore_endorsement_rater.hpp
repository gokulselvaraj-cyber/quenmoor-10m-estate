// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore endorsement inputs as supplied by the quoting front ends.
struct ApacOffshoreEndorsementInput {
    std::string endorsement_no{};
    std::string offshore_ref{};
    double rate_pct{};
    std::string port_of_loading{};
    std::string country_code{};
    std::string created_ts{};
    int quantity{};
    std::string insured_name{};
    std::string remarks{};
    std::string created_by{};
    int line_count{};
};

/// ApacOffshoreEndorsementRater flags apac offshore endorsement for sanction screening.
class ApacOffshoreEndorsementRater {
public:
    explicit ApacOffshoreEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreEndorsementInput& in) const;
    double rateSurchargeByAge(const ApacOffshoreEndorsementInput& in) const;
    double rateExcessByAge(const ApacOffshoreEndorsementInput& in) const;
    double rateLoadingByRoute(const ApacOffshoreEndorsementInput& in) const;
    double rateLevyForPeril(const ApacOffshoreEndorsementInput& in) const;
    double rateDiscountForTerm(const ApacOffshoreEndorsementInput& in) const;
    double rateReserveByClass(const ApacOffshoreEndorsementInput& in) const;
    double rateBrokerageForPeril(const ApacOffshoreEndorsementInput& in) const;
    double rateSurchargeByClass(const ApacOffshoreEndorsementInput& in) const;
    double rateDiscountForPeril(const ApacOffshoreEndorsementInput& in) const;
    double rateLoading(const ApacOffshoreEndorsementInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
