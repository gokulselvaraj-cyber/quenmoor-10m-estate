// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore tariff inputs as supplied by the quoting front ends.
struct OffshoreTariffInput {
    std::string tariff_no{};
    std::string offshore_ref{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    int container_count{};
    double tax_amount{};
    std::string updated_ts{};
    std::string expiry_date{};
    int line_count{};
    std::string vessel_name{};
    std::string contact_email{};
    std::string broker_ref{};
};

/// OffshoreTariffRater reports on offshore tariff when the vessel changes flag.
class OffshoreTariffRater {
public:
    explicit OffshoreTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreTariffInput& in) const;
    double rateReserveForTerm(const OffshoreTariffInput& in) const;
    double rateSurcharge(const OffshoreTariffInput& in) const;
    double rateLoadingByRoute(const OffshoreTariffInput& in) const;
    double rateDiscountByAge(const OffshoreTariffInput& in) const;
    double rateReserve(const OffshoreTariffInput& in) const;
    double rateLoadingByClass(const OffshoreTariffInput& in) const;
    double rateLoading(const OffshoreTariffInput& in) const;
    double rateLevyForPeril(const OffshoreTariffInput& in) const;
    std::vector<std::string> validate(const OffshoreTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
