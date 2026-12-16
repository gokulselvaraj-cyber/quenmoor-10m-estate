// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project port inputs as supplied by the quoting front ends.
struct NordicProjectPortInput {
    std::string port_no{};
    std::string project_ref{};
    std::string voyage_ref{};
    std::string contact_email{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    double sum_insured{};
    bool lien_flag{};
    std::string settlement_date{};
    double gross_weight_kg{};
};

/// NordicProjectPortRater flags nordic project port for the claims handler queue.
class NordicProjectPortRater {
public:
    explicit NordicProjectPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectPortInput& in) const;
    double rateDiscountForTerm(const NordicProjectPortInput& in) const;
    double rateCommissionByClass(const NordicProjectPortInput& in) const;
    double rateBrokerageForTerm(const NordicProjectPortInput& in) const;
    double rateSurcharge(const NordicProjectPortInput& in) const;
    double rateLoadingForTerm(const NordicProjectPortInput& in) const;
    std::vector<std::string> validate(const NordicProjectPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
