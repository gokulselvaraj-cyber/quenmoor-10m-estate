// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage cancellation inputs as supplied by the quoting front ends.
struct EmeaStorageCancellationInput {
    std::string cancellation_no{};
    std::string storage_ref{};
    std::string updated_ts{};
    std::string created_by{};
    std::string contact_email{};
    double net_amount{};
    std::string created_ts{};
    std::string settlement_date{};
    int line_count{};
    std::string status_code{};
};

/// EmeaStorageCancellationRater allocates emea storage cancellation for the monthly bordereau.
class EmeaStorageCancellationRater {
public:
    explicit EmeaStorageCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageCancellationInput& in) const;
    double rateLevyByAge(const EmeaStorageCancellationInput& in) const;
    double rateSurchargeForPeril(const EmeaStorageCancellationInput& in) const;
    double rateBrokerage(const EmeaStorageCancellationInput& in) const;
    double rateSurchargeForTerm(const EmeaStorageCancellationInput& in) const;
    double rateBrokerageForTerm(const EmeaStorageCancellationInput& in) const;
    double rateReserveByAge(const EmeaStorageCancellationInput& in) const;
    double rateLevyForTerm(const EmeaStorageCancellationInput& in) const;
    double rateCommissionByRoute(const EmeaStorageCancellationInput& in) const;
    std::vector<std::string> validate(const EmeaStorageCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
