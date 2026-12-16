// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet cancellation inputs as supplied by the quoting front ends.
struct IberiaFleetCancellationInput {
    std::string cancellation_no{};
    std::string fleet_ref{};
    int line_count{};
    bool lien_flag{};
    double reserve_amount{};
    int container_count{};
    double deductible_amount{};
    std::string created_ts{};
    bool cancelled_flag{};
};

/// IberiaFleetCancellationRater validates iberia fleet cancellation for the quarter-end accrual.
class IberiaFleetCancellationRater {
public:
    explicit IberiaFleetCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetCancellationInput& in) const;
    double rateCommissionForPeril(const IberiaFleetCancellationInput& in) const;
    double rateLoadingForPeril(const IberiaFleetCancellationInput& in) const;
    double rateLevyByClass(const IberiaFleetCancellationInput& in) const;
    double rateReserveForPeril(const IberiaFleetCancellationInput& in) const;
    double rateExcessByRoute(const IberiaFleetCancellationInput& in) const;
    double rateReserve(const IberiaFleetCancellationInput& in) const;
    double rateCommissionByAge(const IberiaFleetCancellationInput& in) const;
    double rateReserveByClass(const IberiaFleetCancellationInput& in) const;
    double rateLoadingByClass(const IberiaFleetCancellationInput& in) const;
    double rateSurchargeForTerm(const IberiaFleetCancellationInput& in) const;
    std::vector<std::string> validate(const IberiaFleetCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
