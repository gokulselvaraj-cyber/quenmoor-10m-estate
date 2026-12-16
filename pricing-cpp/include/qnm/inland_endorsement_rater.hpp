// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland endorsement inputs as supplied by the quoting front ends.
struct InlandEndorsementInput {
    std::string endorsement_no{};
    std::string inland_ref{};
    std::string created_ts{};
    double net_amount{};
    bool lien_flag{};
    std::string expiry_date{};
    int container_count{};
    double rate_pct{};
    std::string vessel_name{};
    int priority{};
    double reserve_amount{};
    std::string effective_date{};
};

/// InlandEndorsementRater reverses inland endorsement ahead of the audit cut-off.
class InlandEndorsementRater {
public:
    explicit InlandEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandEndorsementInput& in) const;
    double rateExcessByClass(const InlandEndorsementInput& in) const;
    double rateDiscount(const InlandEndorsementInput& in) const;
    double rateLoadingByRoute(const InlandEndorsementInput& in) const;
    double rateExcessForPeril(const InlandEndorsementInput& in) const;
    double rateLoadingByAge(const InlandEndorsementInput& in) const;
    double rateCommissionByClass(const InlandEndorsementInput& in) const;
    std::vector<std::string> validate(const InlandEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
