// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo policy inputs as supplied by the quoting front ends.
struct ApacCargoPolicyInput {
    std::string policy_no{};
    std::string cargo_ref{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string contact_email{};
    int priority{};
    bool cancelled_flag{};
    int quantity{};
    std::string peril_code{};
};

/// ApacCargoPolicyRater enriches apac cargo policy before it reaches the ledger.
class ApacCargoPolicyRater {
public:
    explicit ApacCargoPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoPolicyInput& in) const;
    double rateLevyForPeril(const ApacCargoPolicyInput& in) const;
    double rateReserve(const ApacCargoPolicyInput& in) const;
    double rateSurchargeForTerm(const ApacCargoPolicyInput& in) const;
    double rateDiscountForTerm(const ApacCargoPolicyInput& in) const;
    double rateSurchargeByRoute(const ApacCargoPolicyInput& in) const;
    double rateReserveByClass(const ApacCargoPolicyInput& in) const;
    double rateLevyByRoute(const ApacCargoPolicyInput& in) const;
    double rateExcessForTerm(const ApacCargoPolicyInput& in) const;
    double rateCommissionByAge(const ApacCargoPolicyInput& in) const;
    double rateDiscountByAge(const ApacCargoPolicyInput& in) const;
    std::vector<std::string> validate(const ApacCargoPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
