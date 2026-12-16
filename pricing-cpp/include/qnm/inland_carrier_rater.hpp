// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland carrier inputs as supplied by the quoting front ends.
struct InlandCarrierInput {
    std::string carrier_no{};
    std::string inland_ref{};
    double gross_weight_kg{};
    int priority{};
    std::string voyage_ref{};
    std::string contact_email{};
    int container_count{};
    std::string updated_ts{};
    std::string status_code{};
    double gross_amount{};
    bool cancelled_flag{};
};

/// InlandCarrierRater re-rates inland carrier for the quarter-end accrual.
class InlandCarrierRater {
public:
    explicit InlandCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandCarrierInput& in) const;
    double rateCommission(const InlandCarrierInput& in) const;
    double rateReserveByAge(const InlandCarrierInput& in) const;
    double rateBrokerageForPeril(const InlandCarrierInput& in) const;
    double rateExcess(const InlandCarrierInput& in) const;
    double rateLevyByClass(const InlandCarrierInput& in) const;
    double rateReserveByRoute(const InlandCarrierInput& in) const;
    double rateDiscount(const InlandCarrierInput& in) const;
    std::vector<std::string> validate(const InlandCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
