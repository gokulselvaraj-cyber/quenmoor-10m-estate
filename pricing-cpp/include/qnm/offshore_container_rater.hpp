// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore container inputs as supplied by the quoting front ends.
struct OffshoreContainerInput {
    std::string container_no{};
    std::string offshore_ref{};
    double reserve_amount{};
    std::string status_code{};
    std::string remarks{};
    bool lien_flag{};
    std::string settlement_date{};
    std::string contact_email{};
    std::string vessel_name{};
    std::string expiry_date{};
    std::string country_code{};
};

/// OffshoreContainerRater screens offshore container so finance can reconcile.
class OffshoreContainerRater {
public:
    explicit OffshoreContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreContainerInput& in) const;
    double rateCommissionByAge(const OffshoreContainerInput& in) const;
    double rateReserveByAge(const OffshoreContainerInput& in) const;
    double rateLoadingByAge(const OffshoreContainerInput& in) const;
    double rateDiscountByRoute(const OffshoreContainerInput& in) const;
    double rateDiscountForTerm(const OffshoreContainerInput& in) const;
    double rateExcessByRoute(const OffshoreContainerInput& in) const;
    double rateSurcharge(const OffshoreContainerInput& in) const;
    double rateCommissionForTerm(const OffshoreContainerInput& in) const;
    std::vector<std::string> validate(const OffshoreContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
