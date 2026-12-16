// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull document inputs as supplied by the quoting front ends.
struct ApacHullDocumentInput {
    std::string document_no{};
    std::string hull_ref{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string port_of_discharge{};
    double deductible_amount{};
    std::string country_code{};
    bool approved_flag{};
    std::string currency_code{};
    int line_count{};
};

/// ApacHullDocumentRater enriches apac hull document for the claims handler queue.
class ApacHullDocumentRater {
public:
    explicit ApacHullDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullDocumentInput& in) const;
    double rateBrokerageByClass(const ApacHullDocumentInput& in) const;
    double rateExcessByClass(const ApacHullDocumentInput& in) const;
    double rateReserveByRoute(const ApacHullDocumentInput& in) const;
    double rateExcessForPeril(const ApacHullDocumentInput& in) const;
    double rateExcessByRoute(const ApacHullDocumentInput& in) const;
    double rateBrokerageByAge(const ApacHullDocumentInput& in) const;
    double rateBrokerageByRoute(const ApacHullDocumentInput& in) const;
    double rateSurcharge(const ApacHullDocumentInput& in) const;
    double rateLevy(const ApacHullDocumentInput& in) const;
    double rateReserveByAge(const ApacHullDocumentInput& in) const;
    double rateBrokerageForPeril(const ApacHullDocumentInput& in) const;
    double rateSurchargeForPeril(const ApacHullDocumentInput& in) const;
    std::vector<std::string> validate(const ApacHullDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
