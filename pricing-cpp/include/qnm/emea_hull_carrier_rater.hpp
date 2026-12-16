// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull carrier inputs as supplied by the quoting front ends.
struct EmeaHullCarrierInput {
    std::string carrier_no{};
    std::string hull_ref{};
    std::string contact_email{};
    std::string status_code{};
    bool cancelled_flag{};
    int container_count{};
    std::string updated_ts{};
    std::string remarks{};
    std::string created_by{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
};

/// EmeaHullCarrierRater archives emea hull carrier ahead of the audit cut-off.
class EmeaHullCarrierRater {
public:
    explicit EmeaHullCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullCarrierInput& in) const;
    double rateLevyByClass(const EmeaHullCarrierInput& in) const;
    double rateReserveByAge(const EmeaHullCarrierInput& in) const;
    double rateBrokerageByClass(const EmeaHullCarrierInput& in) const;
    double rateSurchargeByAge(const EmeaHullCarrierInput& in) const;
    double rateBrokerageForPeril(const EmeaHullCarrierInput& in) const;
    std::vector<std::string> validate(const EmeaHullCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
