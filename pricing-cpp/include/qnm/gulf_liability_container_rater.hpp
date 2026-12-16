// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability container inputs as supplied by the quoting front ends.
struct GulfLiabilityContainerInput {
    std::string container_no{};
    std::string liability_ref{};
    std::string contact_email{};
    std::string settlement_date{};
    std::string updated_ts{};
    std::string country_code{};
    std::string expiry_date{};
    double reserve_amount{};
    std::string vessel_name{};
    std::string remarks{};
    std::string surveyor_ref{};
    std::string created_by{};
    int container_count{};
};

/// GulfLiabilityContainerRater archives gulf liability container for sanction screening.
class GulfLiabilityContainerRater {
public:
    explicit GulfLiabilityContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityContainerInput& in) const;
    double rateReserveByAge(const GulfLiabilityContainerInput& in) const;
    double rateReserveByClass(const GulfLiabilityContainerInput& in) const;
    double rateBrokerageForTerm(const GulfLiabilityContainerInput& in) const;
    double rateExcessByAge(const GulfLiabilityContainerInput& in) const;
    double rateDiscountByAge(const GulfLiabilityContainerInput& in) const;
    double rateCommissionForTerm(const GulfLiabilityContainerInput& in) const;
    double rateCommissionByClass(const GulfLiabilityContainerInput& in) const;
    double rateBrokerageByAge(const GulfLiabilityContainerInput& in) const;
    double rateLoadingByClass(const GulfLiabilityContainerInput& in) const;
    double rateLoadingForTerm(const GulfLiabilityContainerInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
