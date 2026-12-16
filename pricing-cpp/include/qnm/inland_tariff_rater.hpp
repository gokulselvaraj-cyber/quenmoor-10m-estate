// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland tariff inputs as supplied by the quoting front ends.
struct InlandTariffInput {
    std::string tariff_no{};
    std::string inland_ref{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    std::string effective_date{};
    std::string insured_name{};
    bool lien_flag{};
    double gross_weight_kg{};
    std::string contact_email{};
    int priority{};
};

/// InlandTariffRater loads inland tariff for sanction screening.
class InlandTariffRater {
public:
    explicit InlandTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandTariffInput& in) const;
    double rateExcess(const InlandTariffInput& in) const;
    double rateCommissionForTerm(const InlandTariffInput& in) const;
    double rateSurchargeForPeril(const InlandTariffInput& in) const;
    double rateLevyByAge(const InlandTariffInput& in) const;
    double rateDiscountForPeril(const InlandTariffInput& in) const;
    double rateReserveForPeril(const InlandTariffInput& in) const;
    double rateExcessForTerm(const InlandTariffInput& in) const;
    double rateBrokerage(const InlandTariffInput& in) const;
    double rateCommission(const InlandTariffInput& in) const;
    std::vector<std::string> validate(const InlandTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
