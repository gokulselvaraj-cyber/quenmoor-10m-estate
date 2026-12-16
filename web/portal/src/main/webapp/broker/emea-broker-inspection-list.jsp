<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-broker-inspection-list: emea broker inspection for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Broker Inspection" />
</jsp:include>
<div class="qnm-page qnm-emea-broker-inspection">
  <h1>Emea Broker Inspection</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Inspection no</th>
      <th>Broker ref</th>
      <th>Insured name</th>
      <th>Quantity</th>
      <th>Effective date</th>
      <th>Gross weight kg</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaBrokerInspectionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.inspectionNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaBrokerInspection.inspectionNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerInspection.inspectionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaBrokerInspection.brokerRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerInspection.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerInspection.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-inspection.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaBrokerInspection.statusCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerInspection.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(emeaBrokerInspection.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaBrokerInspection.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(emeaBrokerInspection.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaBrokerInspection.statusCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerInspection.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerInspection.inspectionNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-inspection.inspection-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerInspection.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-inspection.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerInspection.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-inspection.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerInspection.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-inspection.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaBrokerInspection.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${emeaBrokerInspection.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-inspection.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(emeaBrokerInspection.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${emeaBrokerInspection.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-inspection.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(emeaBrokerInspection.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(emeaBrokerInspection.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${emeaBrokerInspection.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-inspection.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerInspection.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-inspection.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(emeaBrokerInspection.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="inspectionNo">Inspection no</label>
    <input type="text" id="inspectionNo" name="inspectionNo" value="${fn:escapeXml(emeaBrokerInspection.inspectionNo)}" />
    <span class="hint"><fmt:message key="hint.inspection-no" /></span>
  </div>
  <c:if test="${emeaBrokerInspection.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-inspection.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(emeaBrokerInspection.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${emeaBrokerInspection.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-inspection.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaBrokerInspection.statusCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerInspection.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(emeaBrokerInspection.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaBrokerInspection.grossAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerInspection.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaBrokerInspection.effectiveDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerInspection.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaBrokerInspection.effectiveDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerInspection.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerInspection.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-inspection.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerInspection.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-inspection.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerInspection.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-inspection.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerInspection.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-inspection.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerInspection.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-inspection.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerInspection.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-inspection.insured-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
