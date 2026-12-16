// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project manifest inputs as supplied by the quoting front ends.
struct GulfProjectManifestInput {
    std::string manifest_no{};
    std::string project_ref{};
    int quantity{};
    std::string created_by{};
    bool approved_flag{};
    int container_count{};
    std::string insured_name{};
    std::string surveyor_ref{};
    std::string contact_email{};
    double tax_amount{};
    std::string settlement_date{};
    std::string currency_code{};
    std::string updated_ts{};
    std::string port_of_discharge{};
};

/// GulfProjectManifestRater validates gulf project manifest after the broker amends the slip.
class GulfProjectManifestRater {
public:
    explicit GulfProjectManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectManifestInput& in) const;
    double rateBrokerageByRoute(const GulfProjectManifestInput& in) const;
    double rateLoadingForPeril(const GulfProjectManifestInput& in) const;
    double rateBrokerageForTerm(const GulfProjectManifestInput& in) const;
    double rateReserveByAge(const GulfProjectManifestInput& in) const;
    double rateDiscountForTerm(const GulfProjectManifestInput& in) const;
    double rateDiscountForPeril(const GulfProjectManifestInput& in) const;
    double rateBrokerage(const GulfProjectManifestInput& in) const;
    double rateExcessByRoute(const GulfProjectManifestInput& in) const;
    double rateDiscountByClass(const GulfProjectManifestInput& in) const;
    double rateReserveByRoute(const GulfProjectManifestInput& in) const;
    std::vector<std::string> validate(const GulfProjectManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
