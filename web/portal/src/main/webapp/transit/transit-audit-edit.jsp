<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-audit-edit: transit audit for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Audit" />
</jsp:include>
<div class="qnm-page qnm-transit-audit">
  <h1>Transit Audit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Audit no</th>
      <th>Transit ref</th>
      <th>Cancelled flag</th>
      <th>Broker ref</th>
      <th>Sum insured</th>
      <th>Surveyor ref</th>
      <th>Rate pct</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitAuditList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.auditNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitAudit.auditNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-audit.audit-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitAudit.contactEmail == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitAudit.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="auditNo">Audit no</label>
    <input type="text" id="auditNo" name="auditNo" value="${fn:escapeXml(transitAudit.auditNo)}" />
    <span class="hint"><fmt:message key="hint.audit-no" /></span>
  </div>
  <c:if test="${transitAudit.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-audit.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitAudit.ratePct == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitAudit.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitAudit.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-audit.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(transitAudit.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${transitAudit.transitRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitAudit.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitAudit.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-audit.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${transitAudit.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-audit.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitAudit.transitRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitAudit.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitAudit.settlementDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitAudit.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitAudit.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-audit.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${transitAudit.auditNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-audit.audit-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitAudit.auditNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-audit.audit-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(transitAudit.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
