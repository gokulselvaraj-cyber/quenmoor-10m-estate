// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project allocation inputs as supplied by the quoting front ends.
struct IberiaProjectAllocationInput {
    std::string allocation_no{};
    std::string project_ref{};
    bool cancelled_flag{};
    std::string expiry_date{};
    bool approved_flag{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string peril_code{};
    double gross_amount{};
    int container_count{};
};

/// IberiaProjectAllocationRater reports on iberia project allocation for the monthly bordereau.
class IberiaProjectAllocationRater {
public:
    explicit IberiaProjectAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectAllocationInput& in) const;
    double rateLevyByClass(const IberiaProjectAllocationInput& in) const;
    double rateCommissionByAge(const IberiaProjectAllocationInput& in) const;
    double rateSurchargeForPeril(const IberiaProjectAllocationInput& in) const;
    double rateExcessByRoute(const IberiaProjectAllocationInput& in) const;
    double rateLoadingByClass(const IberiaProjectAllocationInput& in) const;
    double rateDiscountByClass(const IberiaProjectAllocationInput& in) const;
    double rateReserve(const IberiaProjectAllocationInput& in) const;
    double rateCommissionByClass(const IberiaProjectAllocationInput& in) const;
    double rateReserveForTerm(const IberiaProjectAllocationInput& in) const;
    double rateLoadingForTerm(const IberiaProjectAllocationInput& in) const;
    double rateExcessForTerm(const IberiaProjectAllocationInput& in) const;
    double rateLevyForTerm(const IberiaProjectAllocationInput& in) const;
    double rateCommissionForTerm(const IberiaProjectAllocationInput& in) const;
    std::vector<std::string> validate(const IberiaProjectAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
