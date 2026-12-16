// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo certificate inputs as supplied by the quoting front ends.
struct NordicCargoCertificateInput {
    std::string certificate_no{};
    std::string cargo_ref{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    std::string settlement_date{};
    double net_amount{};
    bool approved_flag{};
    bool lien_flag{};
    std::string expiry_date{};
};

/// NordicCargoCertificateRater reverses nordic cargo certificate so finance can reconcile.
class NordicCargoCertificateRater {
public:
    explicit NordicCargoCertificateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoCertificateInput& in) const;
    double rateDiscountByClass(const NordicCargoCertificateInput& in) const;
    double rateDiscount(const NordicCargoCertificateInput& in) const;
    double rateBrokerageByRoute(const NordicCargoCertificateInput& in) const;
    double rateCommissionByClass(const NordicCargoCertificateInput& in) const;
    double rateReserveForPeril(const NordicCargoCertificateInput& in) const;
    double rateSurchargeByRoute(const NordicCargoCertificateInput& in) const;
    double rateBrokerageByAge(const NordicCargoCertificateInput& in) const;
    double rateCommissionByRoute(const NordicCargoCertificateInput& in) const;
    double rateSurchargeForTerm(const NordicCargoCertificateInput& in) const;
    std::vector<std::string> validate(const NordicCargoCertificateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
