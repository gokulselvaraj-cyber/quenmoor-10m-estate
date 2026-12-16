// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet cancellation inputs as supplied by the quoting front ends.
struct GulfFleetCancellationInput {
    std::string cancellation_no{};
    std::string fleet_ref{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    std::string contact_email{};
    bool approved_flag{};
    int container_count{};
    std::string country_code{};
    std::string expiry_date{};
    std::string cargo_class{};
    int line_count{};
};

/// GulfFleetCancellationRater flags gulf fleet cancellation when the vessel changes flag.
class GulfFleetCancellationRater {
public:
    explicit GulfFleetCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetCancellationInput& in) const;
    double rateReserve(const GulfFleetCancellationInput& in) const;
    double rateDiscount(const GulfFleetCancellationInput& in) const;
    double rateBrokerage(const GulfFleetCancellationInput& in) const;
    double rateCommissionForPeril(const GulfFleetCancellationInput& in) const;
    double rateBrokerageByClass(const GulfFleetCancellationInput& in) const;
    double rateCommission(const GulfFleetCancellationInput& in) const;
    std::vector<std::string> validate(const GulfFleetCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
