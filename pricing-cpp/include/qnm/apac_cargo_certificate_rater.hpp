// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo certificate inputs as supplied by the quoting front ends.
struct ApacCargoCertificateInput {
    std::string certificate_no{};
    std::string cargo_ref{};
    std::string effective_date{};
    double net_amount{};
    double deductible_amount{};
    std::string remarks{};
    bool approved_flag{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string status_code{};
    double tax_amount{};
    std::string surveyor_ref{};
    double reserve_amount{};
};

/// ApacCargoCertificateRater enriches apac cargo certificate before it reaches the ledger.
class ApacCargoCertificateRater {
public:
    explicit ApacCargoCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoCertificateInput& in) const;
    double rateLevy(const ApacCargoCertificateInput& in) const;
    double rateReserveByClass(const ApacCargoCertificateInput& in) const;
    double rateBrokerageForTerm(const ApacCargoCertificateInput& in) const;
    double rateLoadingForPeril(const ApacCargoCertificateInput& in) const;
    double rateCommissionByAge(const ApacCargoCertificateInput& in) const;
    std::vector<std::string> validate(const ApacCargoCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
