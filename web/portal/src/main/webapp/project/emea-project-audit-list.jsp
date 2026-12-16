<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-project-audit-list: emea project audit for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Project Audit" />
</jsp:include>
<div class="qnm-page qnm-emea-project-audit">
  <h1>Emea Project Audit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Audit no</th>
      <th>Project ref</th>
      <th>Net amount</th>
      <th>Status code</th>
      <th>Reserve amount</th>
      <th>Deductible amount</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaProjectAuditList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.auditNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaProjectAudit.portOfLoading == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectAudit.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectAudit.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-audit.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectAudit.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-audit.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectAudit.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-audit.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectAudit.auditNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-audit.audit-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectAudit.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-audit.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectAudit.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-audit.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectAudit.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-audit.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectAudit.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-audit.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaProjectAudit.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${emeaProjectAudit.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-audit.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectAudit.createdTs == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectAudit.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaProjectAudit.netAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectAudit.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaProjectAudit.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${emeaProjectAudit.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-audit.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectAudit.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-audit.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="auditNo">Audit no</label>
    <input type="text" id="auditNo" name="auditNo" value="${fn:escapeXml(emeaProjectAudit.auditNo)}" />
    <span class="hint"><fmt:message key="hint.audit-no" /></span>
  </div>
  <c:if test="${emeaProjectAudit.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-audit.created-ts.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
