// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage port inputs as supplied by the quoting front ends.
struct NordicStoragePortInput {
    std::string port_no{};
    std::string storage_ref{};
    std::string status_code{};
    std::string updated_ts{};
    std::string voyage_ref{};
    double gross_amount{};
    std::string port_of_loading{};
    std::string expiry_date{};
    std::string contact_email{};
    int container_count{};
};

/// NordicStoragePortRater extracts nordic storage port for sanction screening.
class NordicStoragePortRater {
public:
    explicit NordicStoragePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStoragePortInput& in) const;
    double rateSurchargeByRoute(const NordicStoragePortInput& in) const;
    double rateExcessForPeril(const NordicStoragePortInput& in) const;
    double rateBrokerageForTerm(const NordicStoragePortInput& in) const;
    double rateReserveByClass(const NordicStoragePortInput& in) const;
    double rateBrokerageForPeril(const NordicStoragePortInput& in) const;
    double rateExcess(const NordicStoragePortInput& in) const;
    double rateSurchargeByClass(const NordicStoragePortInput& in) const;
    double rateReserveForTerm(const NordicStoragePortInput& in) const;
    double rateReserve(const NordicStoragePortInput& in) const;
    double rateLevyForTerm(const NordicStoragePortInput& in) const;
    double rateExcessByRoute(const NordicStoragePortInput& in) const;
    std::vector<std::string> validate(const NordicStoragePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
