<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-incident-summary: broker incident for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Incident" />
</jsp:include>
<div class="qnm-page qnm-broker-incident">
  <h1>Broker Incident</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Incident no</th>
      <th>Broker ref</th>
      <th>Created ts</th>
      <th>Expiry date</th>
      <th>Effective date</th>
      <th>Currency code</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerIncidentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.incidentNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${brokerIncident.statusCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerIncident.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerIncident.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-incident.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerIncident.incidentNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-incident.incident-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(brokerIncident.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${brokerIncident.incidentNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-incident.incident-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerIncident.taxAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerIncident.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerIncident.incidentNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerIncident.incidentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerIncident.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-incident.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(brokerIncident.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${brokerIncident.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-incident.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(brokerIncident.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${brokerIncident.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-incident.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerIncident.currencyCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerIncident.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerIncident.brokerRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerIncident.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerIncident.countryCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerIncident.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerIncident.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-incident.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerIncident.statusCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerIncident.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerIncident.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-incident.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerIncident.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-incident.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerIncident.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-incident.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerIncident.brokerRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerIncident.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerIncident.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-incident.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(brokerIncident.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(brokerIncident.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${brokerIncident.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-incident.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerIncident.createdTs == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerIncident.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerIncident.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-incident.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerIncident.deductibleAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerIncident.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
