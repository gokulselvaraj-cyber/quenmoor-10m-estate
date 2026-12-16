// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo tariff inputs as supplied by the quoting front ends.
struct EmeaCargoTariffInput {
    std::string tariff_no{};
    std::string cargo_ref{};
    std::string cargo_class{};
    std::string country_code{};
    std::string status_code{};
    bool lien_flag{};
    bool approved_flag{};
    std::string port_of_loading{};
    int line_count{};
    std::string treaty_ref{};
    std::string contact_email{};
    std::string expiry_date{};
    int container_count{};
};

/// EmeaCargoTariffRater extracts emea cargo tariff once the treaty year rolls over.
class EmeaCargoTariffRater {
public:
    explicit EmeaCargoTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoTariffInput& in) const;
    double rateDiscountByAge(const EmeaCargoTariffInput& in) const;
    double rateLevyForTerm(const EmeaCargoTariffInput& in) const;
    double rateSurchargeByClass(const EmeaCargoTariffInput& in) const;
    double rateBrokerageByAge(const EmeaCargoTariffInput& in) const;
    double rateLoadingByRoute(const EmeaCargoTariffInput& in) const;
    double rateLoadingForTerm(const EmeaCargoTariffInput& in) const;
    double rateReserveForTerm(const EmeaCargoTariffInput& in) const;
    double rateBrokerageForPeril(const EmeaCargoTariffInput& in) const;
    double rateLevyForPeril(const EmeaCargoTariffInput& in) const;
    double rateSurcharge(const EmeaCargoTariffInput& in) const;
    double rateExcessForPeril(const EmeaCargoTariffInput& in) const;
    double rateReserveByClass(const EmeaCargoTariffInput& in) const;
    std::vector<std::string> validate(const EmeaCargoTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
