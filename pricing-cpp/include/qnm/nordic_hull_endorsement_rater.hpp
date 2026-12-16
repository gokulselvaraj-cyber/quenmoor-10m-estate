// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull endorsement inputs as supplied by the quoting front ends.
struct NordicHullEndorsementInput {
    std::string endorsement_no{};
    std::string hull_ref{};
    double net_amount{};
    double gross_amount{};
    std::string peril_code{};
    std::string updated_ts{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string currency_code{};
    bool lien_flag{};
    std::string settlement_date{};
};

/// NordicHullEndorsementRater approves nordic hull endorsement when the vessel changes flag.
class NordicHullEndorsementRater {
public:
    explicit NordicHullEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullEndorsementInput& in) const;
    double rateSurchargeForPeril(const NordicHullEndorsementInput& in) const;
    double rateBrokerage(const NordicHullEndorsementInput& in) const;
    double rateCommissionByClass(const NordicHullEndorsementInput& in) const;
    double rateSurchargeForTerm(const NordicHullEndorsementInput& in) const;
    std::vector<std::string> validate(const NordicHullEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
