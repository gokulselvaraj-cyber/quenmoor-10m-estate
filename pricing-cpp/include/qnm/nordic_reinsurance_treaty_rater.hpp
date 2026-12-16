// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance treaty inputs as supplied by the quoting front ends.
struct NordicReinsuranceTreatyInput {
    std::string treaty_no{};
    std::string reinsurance_ref{};
    std::string created_by{};
    std::string insured_name{};
    std::string created_ts{};
    std::string country_code{};
    std::string status_code{};
    std::string remarks{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string settlement_date{};
    bool cancelled_flag{};
    double exposure_amount{};
};

/// NordicReinsuranceTreatyRater reverses nordic reinsurance treaty when the vessel changes flag.
class NordicReinsuranceTreatyRater {
public:
    explicit NordicReinsuranceTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceTreatyInput& in) const;
    double rateSurchargeByClass(const NordicReinsuranceTreatyInput& in) const;
    double rateCommissionByAge(const NordicReinsuranceTreatyInput& in) const;
    double rateSurcharge(const NordicReinsuranceTreatyInput& in) const;
    double rateCommissionForTerm(const NordicReinsuranceTreatyInput& in) const;
    double rateLoadingByAge(const NordicReinsuranceTreatyInput& in) const;
    double rateDiscountForTerm(const NordicReinsuranceTreatyInput& in) const;
    double rateExcessByAge(const NordicReinsuranceTreatyInput& in) const;
    double rateReserve(const NordicReinsuranceTreatyInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
