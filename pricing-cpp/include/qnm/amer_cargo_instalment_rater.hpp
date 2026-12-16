// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo instalment inputs as supplied by the quoting front ends.
struct AmerCargoInstalmentInput {
    std::string instalment_no{};
    std::string cargo_ref{};
    double rate_pct{};
    std::string vessel_name{};
    double gross_amount{};
    int quantity{};
    std::string contact_email{};
    std::string currency_code{};
    int container_count{};
    double net_amount{};
};

/// AmerCargoInstalmentRater reverses amer cargo instalment once the treaty year rolls over.
class AmerCargoInstalmentRater {
public:
    explicit AmerCargoInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoInstalmentInput& in) const;
    double rateExcessForTerm(const AmerCargoInstalmentInput& in) const;
    double rateSurchargeByClass(const AmerCargoInstalmentInput& in) const;
    double rateDiscount(const AmerCargoInstalmentInput& in) const;
    double rateLevyByClass(const AmerCargoInstalmentInput& in) const;
    double rateExcessByClass(const AmerCargoInstalmentInput& in) const;
    double rateLevyForTerm(const AmerCargoInstalmentInput& in) const;
    double rateSurchargeByAge(const AmerCargoInstalmentInput& in) const;
    std::vector<std::string> validate(const AmerCargoInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
