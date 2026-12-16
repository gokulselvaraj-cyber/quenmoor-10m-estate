// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage port inputs as supplied by the quoting front ends.
struct GulfStoragePortInput {
    std::string port_no{};
    std::string storage_ref{};
    std::string created_ts{};
    int quantity{};
    std::string port_of_discharge{};
    std::string contact_email{};
    std::string created_by{};
    std::string effective_date{};
    std::string currency_code{};
    std::string expiry_date{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string vessel_name{};
};

/// GulfStoragePortRater validates gulf storage port for the nightly close.
class GulfStoragePortRater {
public:
    explicit GulfStoragePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStoragePortInput& in) const;
    double rateLoadingByClass(const GulfStoragePortInput& in) const;
    double rateLevyByAge(const GulfStoragePortInput& in) const;
    double rateExcessByAge(const GulfStoragePortInput& in) const;
    double rateCommission(const GulfStoragePortInput& in) const;
    std::vector<std::string> validate(const GulfStoragePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
