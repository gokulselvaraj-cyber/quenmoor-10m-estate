// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo tariff inputs as supplied by the quoting front ends.
struct AmerCargoTariffInput {
    std::string tariff_no{};
    std::string cargo_ref{};
    std::string cargo_class{};
    bool cancelled_flag{};
    std::string insured_name{};
    bool approved_flag{};
    std::string remarks{};
    bool lien_flag{};
    std::string currency_code{};
    std::string created_ts{};
    std::string status_code{};
    std::string expiry_date{};
    double reserve_amount{};
};

/// AmerCargoTariffRater reports on amer cargo tariff ahead of the audit cut-off.
class AmerCargoTariffRater {
public:
    explicit AmerCargoTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoTariffInput& in) const;
    double rateLevyByAge(const AmerCargoTariffInput& in) const;
    double rateDiscountByAge(const AmerCargoTariffInput& in) const;
    double rateCommissionByClass(const AmerCargoTariffInput& in) const;
    double rateLoadingByClass(const AmerCargoTariffInput& in) const;
    double rateLevyForPeril(const AmerCargoTariffInput& in) const;
    double rateLevyForTerm(const AmerCargoTariffInput& in) const;
    double rateLoadingForTerm(const AmerCargoTariffInput& in) const;
    double rateCommissionByAge(const AmerCargoTariffInput& in) const;
    double rateDiscount(const AmerCargoTariffInput& in) const;
    std::vector<std::string> validate(const AmerCargoTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
