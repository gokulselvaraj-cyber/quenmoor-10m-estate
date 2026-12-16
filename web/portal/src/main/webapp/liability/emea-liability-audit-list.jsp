<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-liability-audit-list: emea liability audit when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Liability Audit" />
</jsp:include>
<div class="qnm-page qnm-emea-liability-audit">
  <h1>Emea Liability Audit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Audit no</th>
      <th>Liability ref</th>
      <th>Peril code</th>
      <th>Lien flag</th>
      <th>Settlement date</th>
      <th>Cancelled flag</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaLiabilityAuditList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.auditNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(emeaLiabilityAudit.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaLiabilityAudit.cargoClass == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityAudit.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaLiabilityAudit.settlementDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityAudit.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityAudit.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-audit.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityAudit.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-audit.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaLiabilityAudit.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${emeaLiabilityAudit.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-audit.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityAudit.cargoClass == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityAudit.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityAudit.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-liability-audit.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityAudit.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-audit.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaLiabilityAudit.cancelledFlag == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityAudit.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaLiabilityAudit.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-liability-audit.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaLiabilityAudit.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-liability-audit.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(emeaLiabilityAudit.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaLiabilityAudit.liabilityRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaLiabilityAudit.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
