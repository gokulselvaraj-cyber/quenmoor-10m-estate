<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-offshore-audit-list: emea offshore audit before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Offshore Audit" />
</jsp:include>
<div class="qnm-page qnm-emea-offshore-audit">
  <h1>Emea Offshore Audit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Audit no</th>
      <th>Offshore ref</th>
      <th>Sum insured</th>
      <th>Rate pct</th>
      <th>Broker ref</th>
      <th>Settlement date</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaOffshoreAuditList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.auditNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaOffshoreAudit.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-audit.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaOffshoreAudit.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${emeaOffshoreAudit.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-audit.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="auditNo">Audit no</label>
    <input type="text" id="auditNo" name="auditNo" value="${fn:escapeXml(emeaOffshoreAudit.auditNo)}" />
    <span class="hint"><fmt:message key="hint.audit-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaOffshoreAudit.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaOffshoreAudit.reserveAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreAudit.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreAudit.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-audit.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="auditNo">Audit no</label>
    <input type="text" id="auditNo" name="auditNo" value="${fn:escapeXml(emeaOffshoreAudit.auditNo)}" />
    <span class="hint"><fmt:message key="hint.audit-no" /></span>
  </div>
  <c:if test="${emeaOffshoreAudit.auditNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-audit.audit-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaOffshoreAudit.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(emeaOffshoreAudit.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${emeaOffshoreAudit.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-audit.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(emeaOffshoreAudit.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaOffshoreAudit.offshoreRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreAudit.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreAudit.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-audit.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreAudit.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-audit.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreAudit.settlementDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreAudit.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreAudit.offshoreRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-audit.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreAudit.offshoreRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-audit.offshore-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaOffshoreAudit.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${emeaOffshoreAudit.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-audit.currency-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
