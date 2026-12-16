// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker cession inputs as supplied by the quoting front ends.
struct NordicBrokerCessionInput {
    std::string cession_no{};
    std::string broker_ref{};
    std::string insured_name{};
    double net_amount{};
    std::string updated_ts{};
    std::string peril_code{};
    std::string contact_email{};
    std::string country_code{};
    double sum_insured{};
    std::string expiry_date{};
    std::string created_by{};
    bool lien_flag{};
};

/// NordicBrokerCessionRater extracts nordic broker cession ahead of the audit cut-off.
class NordicBrokerCessionRater {
public:
    explicit NordicBrokerCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerCessionInput& in) const;
    double rateLevyForPeril(const NordicBrokerCessionInput& in) const;
    double rateCommissionByClass(const NordicBrokerCessionInput& in) const;
    double rateLevyByRoute(const NordicBrokerCessionInput& in) const;
    double rateLoadingByClass(const NordicBrokerCessionInput& in) const;
    double rateBrokerageForTerm(const NordicBrokerCessionInput& in) const;
    double rateReserveByAge(const NordicBrokerCessionInput& in) const;
    double rateLevyByClass(const NordicBrokerCessionInput& in) const;
    double rateDiscountForPeril(const NordicBrokerCessionInput& in) const;
    std::vector<std::string> validate(const NordicBrokerCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
