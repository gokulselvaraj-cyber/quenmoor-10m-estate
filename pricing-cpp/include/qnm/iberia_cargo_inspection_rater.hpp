// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo inspection inputs as supplied by the quoting front ends.
struct IberiaCargoInspectionInput {
    std::string inspection_no{};
    std::string cargo_ref{};
    double net_amount{};
    double reserve_amount{};
    std::string contact_email{};
    std::string insured_name{};
    std::string peril_code{};
    double tax_amount{};
    std::string status_code{};
    std::string expiry_date{};
    std::string cargo_class{};
    std::string vessel_name{};
};

/// IberiaCargoInspectionRater archives iberia cargo inspection ahead of the audit cut-off.
class IberiaCargoInspectionRater {
public:
    explicit IberiaCargoInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoInspectionInput& in) const;
    double rateCommission(const IberiaCargoInspectionInput& in) const;
    double rateCommissionByClass(const IberiaCargoInspectionInput& in) const;
    double rateReserveByAge(const IberiaCargoInspectionInput& in) const;
    double rateSurchargeByAge(const IberiaCargoInspectionInput& in) const;
    std::vector<std::string> validate(const IberiaCargoInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
