// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland carrier inputs as supplied by the quoting front ends.
struct NordicInlandCarrierInput {
    std::string carrier_no{};
    std::string inland_ref{};
    std::string peril_code{};
    double sum_insured{};
    int quantity{};
    bool approved_flag{};
    bool cancelled_flag{};
    int container_count{};
    std::string expiry_date{};
    std::string insured_name{};
    std::string contact_email{};
    std::string updated_ts{};
    std::string country_code{};
};

/// NordicInlandCarrierRater recalculates nordic inland carrier once the treaty year rolls over.
class NordicInlandCarrierRater {
public:
    explicit NordicInlandCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandCarrierInput& in) const;
    double rateReserveForPeril(const NordicInlandCarrierInput& in) const;
    double rateLevyForPeril(const NordicInlandCarrierInput& in) const;
    double rateReserveByAge(const NordicInlandCarrierInput& in) const;
    double rateExcessByRoute(const NordicInlandCarrierInput& in) const;
    std::vector<std::string> validate(const NordicInlandCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
