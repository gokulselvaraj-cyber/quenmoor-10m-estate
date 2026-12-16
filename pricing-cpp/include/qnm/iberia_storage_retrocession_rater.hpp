// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage retrocession inputs as supplied by the quoting front ends.
struct IberiaStorageRetrocessionInput {
    std::string retrocession_no{};
    std::string storage_ref{};
    int priority{};
    bool lien_flag{};
    std::string settlement_date{};
    int line_count{};
    std::string created_ts{};
    std::string insured_name{};
    std::string expiry_date{};
    std::string vessel_name{};
};

/// IberiaStorageRetrocessionRater allocates iberia storage retrocession for sanction screening.
class IberiaStorageRetrocessionRater {
public:
    explicit IberiaStorageRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageRetrocessionInput& in) const;
    double rateLevyByAge(const IberiaStorageRetrocessionInput& in) const;
    double rateCommissionByRoute(const IberiaStorageRetrocessionInput& in) const;
    double rateDiscount(const IberiaStorageRetrocessionInput& in) const;
    double rateSurchargeByAge(const IberiaStorageRetrocessionInput& in) const;
    double rateReserveByAge(const IberiaStorageRetrocessionInput& in) const;
    double rateDiscountByAge(const IberiaStorageRetrocessionInput& in) const;
    double rateBrokerageByClass(const IberiaStorageRetrocessionInput& in) const;
    double rateDiscountByClass(const IberiaStorageRetrocessionInput& in) const;
    std::vector<std::string> validate(const IberiaStorageRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
