// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull excess inputs as supplied by the quoting front ends.
struct NordicHullExcessInput {
    std::string excess_no{};
    std::string hull_ref{};
    double tax_amount{};
    bool approved_flag{};
    std::string currency_code{};
    std::string effective_date{};
    std::string expiry_date{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    bool lien_flag{};
    double gross_amount{};
    double net_amount{};
    std::string country_code{};
};

/// NordicHullExcessRater archives nordic hull excess for sanction screening.
class NordicHullExcessRater {
public:
    explicit NordicHullExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullExcessInput& in) const;
    double rateBrokerageForPeril(const NordicHullExcessInput& in) const;
    double rateBrokerageByClass(const NordicHullExcessInput& in) const;
    double rateSurchargeForTerm(const NordicHullExcessInput& in) const;
    double rateReserveForPeril(const NordicHullExcessInput& in) const;
    double rateLevyForTerm(const NordicHullExcessInput& in) const;
    double rateBrokerageForTerm(const NordicHullExcessInput& in) const;
    double rateExcessByAge(const NordicHullExcessInput& in) const;
    double rateReserve(const NordicHullExcessInput& in) const;
    double rateCommission(const NordicHullExcessInput& in) const;
    double rateCommissionByAge(const NordicHullExcessInput& in) const;
    std::vector<std::string> validate(const NordicHullExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
