// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland inspection inputs as supplied by the quoting front ends.
struct GulfInlandInspectionInput {
    std::string inspection_no{};
    std::string inland_ref{};
    bool lien_flag{};
    bool approved_flag{};
    std::string updated_ts{};
    std::string vessel_name{};
    bool cancelled_flag{};
    std::string country_code{};
    std::string remarks{};
    std::string settlement_date{};
    double exposure_amount{};
};

/// GulfInlandInspectionRater screens gulf inland inspection once the treaty year rolls over.
class GulfInlandInspectionRater {
public:
    explicit GulfInlandInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandInspectionInput& in) const;
    double rateDiscountByRoute(const GulfInlandInspectionInput& in) const;
    double rateCommission(const GulfInlandInspectionInput& in) const;
    double rateLoadingForPeril(const GulfInlandInspectionInput& in) const;
    double rateSurcharge(const GulfInlandInspectionInput& in) const;
    double rateLevyByRoute(const GulfInlandInspectionInput& in) const;
    double rateLoadingForTerm(const GulfInlandInspectionInput& in) const;
    double rateReserve(const GulfInlandInspectionInput& in) const;
    std::vector<std::string> validate(const GulfInlandInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
