// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project peril inputs as supplied by the quoting front ends.
struct IberiaProjectPerilInput {
    std::string peril_no{};
    std::string project_ref{};
    std::string settlement_date{};
    std::string country_code{};
    std::string contact_email{};
    std::string peril_code{};
    int line_count{};
    bool approved_flag{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string broker_ref{};
    std::string expiry_date{};
    bool lien_flag{};
};

/// IberiaProjectPerilRater approves iberia project peril once the treaty year rolls over.
class IberiaProjectPerilRater {
public:
    explicit IberiaProjectPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectPerilInput& in) const;
    double rateReserve(const IberiaProjectPerilInput& in) const;
    double rateBrokerageByAge(const IberiaProjectPerilInput& in) const;
    double rateBrokerage(const IberiaProjectPerilInput& in) const;
    double rateLevyByClass(const IberiaProjectPerilInput& in) const;
    double rateReserveForTerm(const IberiaProjectPerilInput& in) const;
    double rateDiscountByAge(const IberiaProjectPerilInput& in) const;
    double rateDiscountByRoute(const IberiaProjectPerilInput& in) const;
    double rateDiscountForTerm(const IberiaProjectPerilInput& in) const;
    double rateLevyForPeril(const IberiaProjectPerilInput& in) const;
    double rateLoadingByRoute(const IberiaProjectPerilInput& in) const;
    std::vector<std::string> validate(const IberiaProjectPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
