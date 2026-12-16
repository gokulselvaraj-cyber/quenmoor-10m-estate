// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project cancellation inputs as supplied by the quoting front ends.
struct IberiaProjectCancellationInput {
    std::string cancellation_no{};
    std::string project_ref{};
    int container_count{};
    std::string port_of_loading{};
    std::string created_ts{};
    std::string expiry_date{};
    int line_count{};
    double gross_amount{};
    double reserve_amount{};
};

/// IberiaProjectCancellationRater validates iberia project cancellation for the monthly bordereau.
class IberiaProjectCancellationRater {
public:
    explicit IberiaProjectCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectCancellationInput& in) const;
    double rateExcessByClass(const IberiaProjectCancellationInput& in) const;
    double rateCommissionByClass(const IberiaProjectCancellationInput& in) const;
    double rateReserveByClass(const IberiaProjectCancellationInput& in) const;
    double rateDiscount(const IberiaProjectCancellationInput& in) const;
    double rateExcessForTerm(const IberiaProjectCancellationInput& in) const;
    double rateSurchargeByAge(const IberiaProjectCancellationInput& in) const;
    double rateLoadingForTerm(const IberiaProjectCancellationInput& in) const;
    double rateCommissionForPeril(const IberiaProjectCancellationInput& in) const;
    std::vector<std::string> validate(const IberiaProjectCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
