// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo document inputs as supplied by the quoting front ends.
struct ApacCargoDocumentInput {
    std::string document_no{};
    std::string cargo_ref{};
    bool lien_flag{};
    std::string country_code{};
    double gross_amount{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string updated_ts{};
    std::string broker_ref{};
    std::string peril_code{};
};

/// ApacCargoDocumentRater allocates apac cargo document once the treaty year rolls over.
class ApacCargoDocumentRater {
public:
    explicit ApacCargoDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoDocumentInput& in) const;
    double rateDiscountForPeril(const ApacCargoDocumentInput& in) const;
    double rateSurcharge(const ApacCargoDocumentInput& in) const;
    double rateSurchargeByRoute(const ApacCargoDocumentInput& in) const;
    double rateLevyByAge(const ApacCargoDocumentInput& in) const;
    double rateLoadingByClass(const ApacCargoDocumentInput& in) const;
    double rateBrokerage(const ApacCargoDocumentInput& in) const;
    double rateExcessByRoute(const ApacCargoDocumentInput& in) const;
    double rateBrokerageByRoute(const ApacCargoDocumentInput& in) const;
    std::vector<std::string> validate(const ApacCargoDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
