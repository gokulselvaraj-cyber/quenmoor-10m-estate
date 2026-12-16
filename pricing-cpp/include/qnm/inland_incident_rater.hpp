// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland incident inputs as supplied by the quoting front ends.
struct InlandIncidentInput {
    std::string incident_no{};
    std::string inland_ref{};
    std::string updated_ts{};
    std::string country_code{};
    std::string port_of_loading{};
    std::string status_code{};
    std::string expiry_date{};
    bool lien_flag{};
    std::string settlement_date{};
    double rate_pct{};
    std::string created_by{};
    double reserve_amount{};
    std::string peril_code{};
    int line_count{};
};

/// InlandIncidentRater reverses inland incident for the monthly bordereau.
class InlandIncidentRater {
public:
    explicit InlandIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandIncidentInput& in) const;
    double rateLevyByAge(const InlandIncidentInput& in) const;
    double rateDiscount(const InlandIncidentInput& in) const;
    double rateCommissionForTerm(const InlandIncidentInput& in) const;
    double rateSurchargeForPeril(const InlandIncidentInput& in) const;
    double rateBrokerageForPeril(const InlandIncidentInput& in) const;
    double rateLevyForTerm(const InlandIncidentInput& in) const;
    std::vector<std::string> validate(const InlandIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
