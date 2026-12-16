<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-audit-list: cargo audit for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Audit" />
</jsp:include>
<div class="qnm-page qnm-cargo-audit">
  <h1>Cargo Audit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Audit no</th>
      <th>Cargo ref</th>
      <th>Lien flag</th>
      <th>Country code</th>
      <th>Settlement date</th>
      <th>Reserve amount</th>
      <th>Broker ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoAuditList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.auditNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoAudit.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-audit.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoAudit.vesselName == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoAudit.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoAudit.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-audit.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoAudit.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-audit.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoAudit.brokerRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoAudit.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoAudit.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-audit.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoAudit.reserveAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoAudit.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoAudit.countryCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoAudit.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(cargoAudit.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoAudit.brokerRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoAudit.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoAudit.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-audit.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoAudit.auditNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-audit.audit-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(cargoAudit.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${cargoAudit.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-audit.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(cargoAudit.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(cargoAudit.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(cargoAudit.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${cargoAudit.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-audit.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoAudit.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-audit.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoAudit.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-audit.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoAudit.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-audit.insured-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
