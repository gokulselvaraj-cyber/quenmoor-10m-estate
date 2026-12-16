// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo container inputs as supplied by the quoting front ends.
struct AmerCargoContainerInput {
    std::string container_no{};
    std::string cargo_ref{};
    std::string currency_code{};
    double net_amount{};
    std::string remarks{};
    std::string insured_name{};
    std::string country_code{};
    std::string created_ts{};
    std::string broker_ref{};
    double rate_pct{};
    double gross_amount{};
    std::string updated_ts{};
    std::string created_by{};
};

/// AmerCargoContainerRater posts amer cargo container once the treaty year rolls over.
class AmerCargoContainerRater {
public:
    explicit AmerCargoContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoContainerInput& in) const;
    double rateLoading(const AmerCargoContainerInput& in) const;
    double rateExcessForTerm(const AmerCargoContainerInput& in) const;
    double rateSurcharge(const AmerCargoContainerInput& in) const;
    double rateCommissionForTerm(const AmerCargoContainerInput& in) const;
    double rateSurchargeByAge(const AmerCargoContainerInput& in) const;
    double rateReserveByAge(const AmerCargoContainerInput& in) const;
    double rateBrokerage(const AmerCargoContainerInput& in) const;
    double rateExcessForPeril(const AmerCargoContainerInput& in) const;
    double rateBrokerageForTerm(const AmerCargoContainerInput& in) const;
    std::vector<std::string> validate(const AmerCargoContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
