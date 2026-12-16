<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-audit-search: cargo audit when the surveyor report arrives --%>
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
  <c:if test="${cargoAudit.cargoRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-audit.cargo-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(cargoAudit.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(cargoAudit.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoAudit.reserveAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoAudit.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(cargoAudit.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${cargoAudit.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-audit.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoAudit.cargoRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoAudit.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="auditNo">Audit no</label>
    <input type="text" id="auditNo" name="auditNo" value="${fn:escapeXml(cargoAudit.auditNo)}" />
    <span class="hint"><fmt:message key="hint.audit-no" /></span>
  </div>
  <c:if test="${cargoAudit.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-audit.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoAudit.lienFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoAudit.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoAudit.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-audit.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoAudit.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-audit.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoAudit.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-audit.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoAudit.auditNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-audit.audit-no.notice" />
    </div>
  </c:if>
  <c:if test="${cargoAudit.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-audit.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoAudit.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-audit.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoAudit.settlementDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoAudit.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoAudit.reserveAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoAudit.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
