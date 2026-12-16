// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore bordereau inputs as supplied by the quoting front ends.
struct EmeaOffshoreBordereauInput {
    std::string bordereau_no{};
    std::string offshore_ref{};
    std::string expiry_date{};
    std::string contact_email{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    double gross_amount{};
    std::string remarks{};
    bool lien_flag{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    std::string created_by{};
    std::string settlement_date{};
};

/// EmeaOffshoreBordereauRater archives emea offshore bordereau so finance can reconcile.
class EmeaOffshoreBordereauRater {
public:
    explicit EmeaOffshoreBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreBordereauInput& in) const;
    double rateLoading(const EmeaOffshoreBordereauInput& in) const;
    double rateDiscountForPeril(const EmeaOffshoreBordereauInput& in) const;
    double rateExcessByRoute(const EmeaOffshoreBordereauInput& in) const;
    double rateReserveForPeril(const EmeaOffshoreBordereauInput& in) const;
    double rateReserveByClass(const EmeaOffshoreBordereauInput& in) const;
    double rateExcessForPeril(const EmeaOffshoreBordereauInput& in) const;
    double rateExcess(const EmeaOffshoreBordereauInput& in) const;
    double rateReserve(const EmeaOffshoreBordereauInput& in) const;
    double rateSurchargeForPeril(const EmeaOffshoreBordereauInput& in) const;
    double rateDiscountByAge(const EmeaOffshoreBordereauInput& in) const;
    double rateBrokerageByRoute(const EmeaOffshoreBordereauInput& in) const;
    double rateReserveByAge(const EmeaOffshoreBordereauInput& in) const;
    double rateExcessForTerm(const EmeaOffshoreBordereauInput& in) const;
    double rateExcessByAge(const EmeaOffshoreBordereauInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
