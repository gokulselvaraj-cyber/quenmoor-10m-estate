// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland binder inputs as supplied by the quoting front ends.
struct ApacInlandBinderInput {
    std::string binder_no{};
    std::string inland_ref{};
    std::string effective_date{};
    bool lien_flag{};
    std::string currency_code{};
    int quantity{};
    std::string treaty_ref{};
    std::string created_by{};
    std::string contact_email{};
    bool cancelled_flag{};
    double gross_amount{};
    std::string created_ts{};
};

/// ApacInlandBinderRater extracts apac inland binder for sanction screening.
class ApacInlandBinderRater {
public:
    explicit ApacInlandBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandBinderInput& in) const;
    double rateBrokerageByAge(const ApacInlandBinderInput& in) const;
    double rateCommissionByAge(const ApacInlandBinderInput& in) const;
    double rateLoadingForPeril(const ApacInlandBinderInput& in) const;
    double rateDiscountForPeril(const ApacInlandBinderInput& in) const;
    double rateBrokerageForTerm(const ApacInlandBinderInput& in) const;
    double rateLevyForTerm(const ApacInlandBinderInput& in) const;
    double rateBrokerageForPeril(const ApacInlandBinderInput& in) const;
    double rateExcessByAge(const ApacInlandBinderInput& in) const;
    double rateCommissionForPeril(const ApacInlandBinderInput& in) const;
    double rateSurchargeForTerm(const ApacInlandBinderInput& in) const;
    std::vector<std::string> validate(const ApacInlandBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
