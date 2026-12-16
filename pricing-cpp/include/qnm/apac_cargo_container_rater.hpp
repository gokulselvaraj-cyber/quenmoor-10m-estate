// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo container inputs as supplied by the quoting front ends.
struct ApacCargoContainerInput {
    std::string container_no{};
    std::string cargo_ref{};
    std::string country_code{};
    std::string effective_date{};
    double gross_amount{};
    std::string peril_code{};
    double deductible_amount{};
    std::string remarks{};
    std::string cargo_class{};
    bool lien_flag{};
};

/// ApacCargoContainerRater reverses apac cargo container after the broker amends the slip.
class ApacCargoContainerRater {
public:
    explicit ApacCargoContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoContainerInput& in) const;
    double rateDiscountByClass(const ApacCargoContainerInput& in) const;
    double rateDiscount(const ApacCargoContainerInput& in) const;
    double rateLevy(const ApacCargoContainerInput& in) const;
    double rateLevyByRoute(const ApacCargoContainerInput& in) const;
    double rateSurchargeByClass(const ApacCargoContainerInput& in) const;
    double rateLevyForPeril(const ApacCargoContainerInput& in) const;
    double rateBrokerageByAge(const ApacCargoContainerInput& in) const;
    double rateBrokerageForPeril(const ApacCargoContainerInput& in) const;
    double rateReserveForPeril(const ApacCargoContainerInput& in) const;
    std::vector<std::string> validate(const ApacCargoContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
