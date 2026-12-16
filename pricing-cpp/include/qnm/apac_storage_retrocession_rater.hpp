// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage retrocession inputs as supplied by the quoting front ends.
struct ApacStorageRetrocessionInput {
    std::string retrocession_no{};
    std::string storage_ref{};
    std::string remarks{};
    std::string port_of_loading{};
    double reserve_amount{};
    double sum_insured{};
    std::string expiry_date{};
    double gross_weight_kg{};
    std::string vessel_name{};
    int line_count{};
    std::string port_of_discharge{};
    std::string currency_code{};
    bool cancelled_flag{};
    double gross_amount{};
};

/// ApacStorageRetrocessionRater recalculates apac storage retrocession for the monthly bordereau.
class ApacStorageRetrocessionRater {
public:
    explicit ApacStorageRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageRetrocessionInput& in) const;
    double rateExcess(const ApacStorageRetrocessionInput& in) const;
    double rateLoadingByClass(const ApacStorageRetrocessionInput& in) const;
    double rateCommissionForPeril(const ApacStorageRetrocessionInput& in) const;
    double rateSurchargeForTerm(const ApacStorageRetrocessionInput& in) const;
    double rateExcessByRoute(const ApacStorageRetrocessionInput& in) const;
    double rateReserveForPeril(const ApacStorageRetrocessionInput& in) const;
    double rateDiscountByRoute(const ApacStorageRetrocessionInput& in) const;
    std::vector<std::string> validate(const ApacStorageRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
