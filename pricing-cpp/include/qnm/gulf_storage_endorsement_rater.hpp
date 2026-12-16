// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage endorsement inputs as supplied by the quoting front ends.
struct GulfStorageEndorsementInput {
    std::string endorsement_no{};
    std::string storage_ref{};
    int line_count{};
    std::string vessel_name{};
    int quantity{};
    double net_amount{};
    std::string contact_email{};
    std::string peril_code{};
    std::string port_of_loading{};
    std::string expiry_date{};
    bool cancelled_flag{};
    std::string status_code{};
    double gross_weight_kg{};
    std::string created_by{};
};

/// GulfStorageEndorsementRater extracts gulf storage endorsement for the quarter-end accrual.
class GulfStorageEndorsementRater {
public:
    explicit GulfStorageEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageEndorsementInput& in) const;
    double rateCommissionForPeril(const GulfStorageEndorsementInput& in) const;
    double rateSurcharge(const GulfStorageEndorsementInput& in) const;
    double rateReserveByClass(const GulfStorageEndorsementInput& in) const;
    double rateReserveByRoute(const GulfStorageEndorsementInput& in) const;
    double rateDiscount(const GulfStorageEndorsementInput& in) const;
    double rateLevy(const GulfStorageEndorsementInput& in) const;
    double rateLevyForPeril(const GulfStorageEndorsementInput& in) const;
    double rateExcessByRoute(const GulfStorageEndorsementInput& in) const;
    double rateExcessByClass(const GulfStorageEndorsementInput& in) const;
    double rateBrokerageByRoute(const GulfStorageEndorsementInput& in) const;
    double rateDiscountByRoute(const GulfStorageEndorsementInput& in) const;
    std::vector<std::string> validate(const GulfStorageEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
