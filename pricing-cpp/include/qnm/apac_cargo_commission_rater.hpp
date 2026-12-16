// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo commission inputs as supplied by the quoting front ends.
struct ApacCargoCommissionInput {
    std::string commission_no{};
    std::string cargo_ref{};
    std::string port_of_discharge{};
    std::string insured_name{};
    double rate_pct{};
    int priority{};
    std::string cargo_class{};
    int container_count{};
    std::string updated_ts{};
    double gross_amount{};
    int quantity{};
    bool lien_flag{};
    bool approved_flag{};
};

/// ApacCargoCommissionRater reports on apac cargo commission for the claims handler queue.
class ApacCargoCommissionRater {
public:
    explicit ApacCargoCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoCommissionInput& in) const;
    double rateDiscount(const ApacCargoCommissionInput& in) const;
    double rateCommissionByAge(const ApacCargoCommissionInput& in) const;
    double rateReserveForTerm(const ApacCargoCommissionInput& in) const;
    double rateSurchargeByClass(const ApacCargoCommissionInput& in) const;
    double rateDiscountByRoute(const ApacCargoCommissionInput& in) const;
    std::vector<std::string> validate(const ApacCargoCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
