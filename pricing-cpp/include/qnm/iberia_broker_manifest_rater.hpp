// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker manifest inputs as supplied by the quoting front ends.
struct IberiaBrokerManifestInput {
    std::string manifest_no{};
    std::string broker_ref{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string created_by{};
    int line_count{};
    std::string port_of_loading{};
    std::string created_ts{};
    std::string status_code{};
    std::string effective_date{};
    std::string settlement_date{};
};

/// IberiaBrokerManifestRater approves iberia broker manifest for the monthly bordereau.
class IberiaBrokerManifestRater {
public:
    explicit IberiaBrokerManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerManifestInput& in) const;
    double rateBrokerageByClass(const IberiaBrokerManifestInput& in) const;
    double rateLevyForTerm(const IberiaBrokerManifestInput& in) const;
    double rateDiscount(const IberiaBrokerManifestInput& in) const;
    double rateDiscountByAge(const IberiaBrokerManifestInput& in) const;
    double rateExcessForPeril(const IberiaBrokerManifestInput& in) const;
    double rateExcessByClass(const IberiaBrokerManifestInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
