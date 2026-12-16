// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore endorsement inputs as supplied by the quoting front ends.
struct OffshoreEndorsementInput {
    std::string endorsement_no{};
    std::string offshore_ref{};
    int container_count{};
    std::string cargo_class{};
    std::string insured_name{};
    bool cancelled_flag{};
    bool approved_flag{};
    std::string expiry_date{};
    std::string broker_ref{};
    double tax_amount{};
    std::string currency_code{};
    std::string port_of_loading{};
    double reserve_amount{};
};

/// OffshoreEndorsementRater loads offshore endorsement once the treaty year rolls over.
class OffshoreEndorsementRater {
public:
    explicit OffshoreEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreEndorsementInput& in) const;
    double rateReserveByClass(const OffshoreEndorsementInput& in) const;
    double rateLevyByAge(const OffshoreEndorsementInput& in) const;
    double rateReserveByAge(const OffshoreEndorsementInput& in) const;
    double rateExcessForPeril(const OffshoreEndorsementInput& in) const;
    double rateLoadingForPeril(const OffshoreEndorsementInput& in) const;
    double rateLevyForPeril(const OffshoreEndorsementInput& in) const;
    std::vector<std::string> validate(const OffshoreEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
