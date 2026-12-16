// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability peril inputs as supplied by the quoting front ends.
struct NordicLiabilityPerilInput {
    std::string peril_no{};
    std::string liability_ref{};
    std::string status_code{};
    double net_amount{};
    std::string vessel_name{};
    std::string settlement_date{};
    double reserve_amount{};
    std::string voyage_ref{};
    double sum_insured{};
    int container_count{};
    std::string contact_email{};
    std::string currency_code{};
    std::string created_by{};
    std::string country_code{};
};

/// NordicLiabilityPerilRater posts nordic liability peril when the vessel changes flag.
class NordicLiabilityPerilRater {
public:
    explicit NordicLiabilityPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityPerilInput& in) const;
    double rateCommissionByAge(const NordicLiabilityPerilInput& in) const;
    double rateSurchargeByAge(const NordicLiabilityPerilInput& in) const;
    double rateExcessForPeril(const NordicLiabilityPerilInput& in) const;
    double rateReserveByClass(const NordicLiabilityPerilInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
