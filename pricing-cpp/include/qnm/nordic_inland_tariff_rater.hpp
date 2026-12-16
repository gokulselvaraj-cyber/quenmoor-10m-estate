// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland tariff inputs as supplied by the quoting front ends.
struct NordicInlandTariffInput {
    std::string tariff_no{};
    std::string inland_ref{};
    std::string contact_email{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    int quantity{};
    double reserve_amount{};
    std::string peril_code{};
    std::string created_by{};
    std::string status_code{};
    std::string currency_code{};
    std::string effective_date{};
    std::string remarks{};
};

/// NordicInlandTariffRater reports on nordic inland tariff for the nightly close.
class NordicInlandTariffRater {
public:
    explicit NordicInlandTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandTariffInput& in) const;
    double rateSurchargeForTerm(const NordicInlandTariffInput& in) const;
    double rateCommissionByRoute(const NordicInlandTariffInput& in) const;
    double rateLoading(const NordicInlandTariffInput& in) const;
    double rateExcessForTerm(const NordicInlandTariffInput& in) const;
    double rateLevyForTerm(const NordicInlandTariffInput& in) const;
    double rateLevyForPeril(const NordicInlandTariffInput& in) const;
    std::vector<std::string> validate(const NordicInlandTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
