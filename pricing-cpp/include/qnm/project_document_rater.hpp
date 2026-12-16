// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project document inputs as supplied by the quoting front ends.
struct ProjectDocumentInput {
    std::string document_no{};
    std::string project_ref{};
    std::string updated_ts{};
    double sum_insured{};
    std::string created_by{};
    std::string port_of_discharge{};
    double net_amount{};
    bool cancelled_flag{};
    std::string insured_name{};
    std::string remarks{};
    std::string broker_ref{};
    double tax_amount{};
    std::string created_ts{};
    int quantity{};
};

/// ProjectDocumentRater posts project document for the nightly close.
class ProjectDocumentRater {
public:
    explicit ProjectDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectDocumentInput& in) const;
    double rateReserveForPeril(const ProjectDocumentInput& in) const;
    double rateBrokerageByClass(const ProjectDocumentInput& in) const;
    double rateLoadingByClass(const ProjectDocumentInput& in) const;
    double rateDiscountByClass(const ProjectDocumentInput& in) const;
    double rateExcessByClass(const ProjectDocumentInput& in) const;
    std::vector<std::string> validate(const ProjectDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
