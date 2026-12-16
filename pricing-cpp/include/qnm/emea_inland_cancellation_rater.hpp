// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland cancellation inputs as supplied by the quoting front ends.
struct EmeaInlandCancellationInput {
    std::string cancellation_no{};
    std::string inland_ref{};
    double net_amount{};
    double rate_pct{};
    std::string updated_ts{};
    bool lien_flag{};
    std::string settlement_date{};
    int line_count{};
    double sum_insured{};
    std::string created_ts{};
    std::string remarks{};
    std::string peril_code{};
    int priority{};
    std::string insured_name{};
};

/// EmeaInlandCancellationRater recalculates emea inland cancellation for the monthly bordereau.
class EmeaInlandCancellationRater {
public:
    explicit EmeaInlandCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandCancellationInput& in) const;
    double rateBrokerageForPeril(const EmeaInlandCancellationInput& in) const;
    double rateCommissionForTerm(const EmeaInlandCancellationInput& in) const;
    double rateSurcharge(const EmeaInlandCancellationInput& in) const;
    double rateDiscountForTerm(const EmeaInlandCancellationInput& in) const;
    double rateCommissionByAge(const EmeaInlandCancellationInput& in) const;
    double rateExcessByAge(const EmeaInlandCancellationInput& in) const;
    double rateReserveForPeril(const EmeaInlandCancellationInput& in) const;
    double rateCommission(const EmeaInlandCancellationInput& in) const;
    double rateSurchargeForPeril(const EmeaInlandCancellationInput& in) const;
    double rateLevyForPeril(const EmeaInlandCancellationInput& in) const;
    std::vector<std::string> validate(const EmeaInlandCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
