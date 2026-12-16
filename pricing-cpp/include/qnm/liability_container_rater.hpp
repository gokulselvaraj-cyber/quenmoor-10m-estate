// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability container inputs as supplied by the quoting front ends.
struct LiabilityContainerInput {
    std::string container_no{};
    std::string liability_ref{};
    std::string insured_name{};
    bool lien_flag{};
    std::string remarks{};
    std::string peril_code{};
    std::string settlement_date{};
    std::string currency_code{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string status_code{};
    std::string expiry_date{};
    bool approved_flag{};
    double exposure_amount{};
};

/// LiabilityContainerRater reverses liability container after the broker amends the slip.
class LiabilityContainerRater {
public:
    explicit LiabilityContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityContainerInput& in) const;
    double rateCommissionByAge(const LiabilityContainerInput& in) const;
    double rateCommissionForTerm(const LiabilityContainerInput& in) const;
    double rateDiscountByAge(const LiabilityContainerInput& in) const;
    double rateLevyByAge(const LiabilityContainerInput& in) const;
    double rateLoadingByRoute(const LiabilityContainerInput& in) const;
    double rateLoadingByAge(const LiabilityContainerInput& in) const;
    double rateBrokerageForPeril(const LiabilityContainerInput& in) const;
    double rateLevyForTerm(const LiabilityContainerInput& in) const;
    double rateLoading(const LiabilityContainerInput& in) const;
    double rateExcessForPeril(const LiabilityContainerInput& in) const;
    std::vector<std::string> validate(const LiabilityContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
