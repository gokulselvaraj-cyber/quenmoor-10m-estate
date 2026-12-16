// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage commission inputs as supplied by the quoting front ends.
struct GulfStorageCommissionInput {
    std::string commission_no{};
    std::string storage_ref{};
    std::string cargo_class{};
    std::string country_code{};
    int line_count{};
    int container_count{};
    std::string port_of_loading{};
    double gross_amount{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string updated_ts{};
};

/// GulfStorageCommissionRater posts gulf storage commission after the broker amends the slip.
class GulfStorageCommissionRater {
public:
    explicit GulfStorageCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageCommissionInput& in) const;
    double rateExcessForTerm(const GulfStorageCommissionInput& in) const;
    double rateSurchargeByRoute(const GulfStorageCommissionInput& in) const;
    double rateSurchargeByClass(const GulfStorageCommissionInput& in) const;
    double rateCommissionForTerm(const GulfStorageCommissionInput& in) const;
    double rateSurchargeForTerm(const GulfStorageCommissionInput& in) const;
    double rateLevyByAge(const GulfStorageCommissionInput& in) const;
    double rateLevyByRoute(const GulfStorageCommissionInput& in) const;
    double rateReserve(const GulfStorageCommissionInput& in) const;
    std::vector<std::string> validate(const GulfStorageCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
