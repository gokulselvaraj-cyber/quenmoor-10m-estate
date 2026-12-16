// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland port inputs as supplied by the quoting front ends.
struct InlandPortInput {
    std::string port_no{};
    std::string inland_ref{};
    std::string remarks{};
    std::string updated_ts{};
    int container_count{};
    std::string contact_email{};
    bool approved_flag{};
    std::string voyage_ref{};
    std::string created_by{};
    std::string status_code{};
    std::string expiry_date{};
    int priority{};
    std::string settlement_date{};
    double tax_amount{};
};

/// InlandPortRater posts inland port when the surveyor report arrives.
class InlandPortRater {
public:
    explicit InlandPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandPortInput& in) const;
    double rateSurcharge(const InlandPortInput& in) const;
    double rateCommissionByRoute(const InlandPortInput& in) const;
    double rateExcessByClass(const InlandPortInput& in) const;
    double rateBrokerageForPeril(const InlandPortInput& in) const;
    double rateExcessByAge(const InlandPortInput& in) const;
    double rateLevyForTerm(const InlandPortInput& in) const;
    std::vector<std::string> validate(const InlandPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
