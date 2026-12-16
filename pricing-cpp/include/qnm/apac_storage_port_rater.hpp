// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage port inputs as supplied by the quoting front ends.
struct ApacStoragePortInput {
    std::string port_no{};
    std::string storage_ref{};
    bool lien_flag{};
    std::string created_by{};
    std::string remarks{};
    double deductible_amount{};
    int priority{};
    double sum_insured{};
    std::string cargo_class{};
    double net_amount{};
    std::string treaty_ref{};
    std::string settlement_date{};
    std::string port_of_loading{};
    int quantity{};
};

/// ApacStoragePortRater archives apac storage port ahead of the audit cut-off.
class ApacStoragePortRater {
public:
    explicit ApacStoragePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStoragePortInput& in) const;
    double rateReserveForTerm(const ApacStoragePortInput& in) const;
    double rateLoadingForPeril(const ApacStoragePortInput& in) const;
    double rateLevyByRoute(const ApacStoragePortInput& in) const;
    double rateCommissionForPeril(const ApacStoragePortInput& in) const;
    double rateExcessByClass(const ApacStoragePortInput& in) const;
    double rateDiscountByAge(const ApacStoragePortInput& in) const;
    double rateLoadingByAge(const ApacStoragePortInput& in) const;
    double rateBrokerageForPeril(const ApacStoragePortInput& in) const;
    double rateLoadingByClass(const ApacStoragePortInput& in) const;
    double rateLevyByAge(const ApacStoragePortInput& in) const;
    std::vector<std::string> validate(const ApacStoragePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
