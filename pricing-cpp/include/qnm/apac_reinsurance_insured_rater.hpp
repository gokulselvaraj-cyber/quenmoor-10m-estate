// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance insured inputs as supplied by the quoting front ends.
struct ApacReinsuranceInsuredInput {
    std::string insured_no{};
    std::string reinsurance_ref{};
    std::string updated_ts{};
    double tax_amount{};
    int container_count{};
    std::string remarks{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    double gross_amount{};
    int quantity{};
    std::string currency_code{};
};

/// ApacReinsuranceInsuredRater enriches apac reinsurance insured after the broker amends the slip.
class ApacReinsuranceInsuredRater {
public:
    explicit ApacReinsuranceInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceInsuredInput& in) const;
    double rateReserveForPeril(const ApacReinsuranceInsuredInput& in) const;
    double rateSurchargeForTerm(const ApacReinsuranceInsuredInput& in) const;
    double rateBrokerage(const ApacReinsuranceInsuredInput& in) const;
    double rateExcessByAge(const ApacReinsuranceInsuredInput& in) const;
    double rateDiscount(const ApacReinsuranceInsuredInput& in) const;
    double rateCommissionByClass(const ApacReinsuranceInsuredInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
