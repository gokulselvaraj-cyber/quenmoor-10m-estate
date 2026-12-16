<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-audit-search: hull audit for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Audit" />
</jsp:include>
<div class="qnm-page qnm-hull-audit">
  <h1>Hull Audit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Audit no</th>
      <th>Hull ref</th>
      <th>Cargo class</th>
      <th>Line count</th>
      <th>Created ts</th>
      <th>Voyage ref</th>
      <th>Settlement date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullAuditList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.auditNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${hullAudit.settlementDate == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAudit.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullAudit.createdTs == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAudit.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullAudit.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-audit.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullAudit.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-audit.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullAudit.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-audit.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullAudit.lineCount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAudit.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullAudit.lineCount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAudit.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullAudit.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-audit.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(hullAudit.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${hullAudit.settlementDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAudit.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullAudit.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-audit.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullAudit.cargoClass == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAudit.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullAudit.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-audit.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullAudit.auditNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAudit.auditNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(hullAudit.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${hullAudit.taxAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullAudit.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullAudit.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-audit.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullAudit.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-audit.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullAudit.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-audit.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullAudit.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-audit.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullAudit.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:if test="${hullAudit.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-audit.cargo-class.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
