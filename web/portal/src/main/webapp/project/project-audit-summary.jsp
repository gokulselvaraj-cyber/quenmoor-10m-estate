<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-audit-summary: project audit so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Audit" />
</jsp:include>
<div class="qnm-page qnm-project-audit">
  <h1>Project Audit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Audit no</th>
      <th>Project ref</th>
      <th>Updated ts</th>
      <th>Gross amount</th>
      <th>Expiry date</th>
      <th>Created ts</th>
      <th>Approved flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectAuditList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.auditNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(projectAudit.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${projectAudit.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-audit.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${projectAudit.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-audit.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(projectAudit.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${projectAudit.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-audit.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectAudit.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-audit.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${projectAudit.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-audit.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectAudit.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-audit.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${projectAudit.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-audit.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectAudit.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-audit.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(projectAudit.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${projectAudit.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-audit.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectAudit.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-audit.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectAudit.lienFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectAudit.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectAudit.lienFlag == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectAudit.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(projectAudit.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${projectAudit.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-audit.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectAudit.lienFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectAudit.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectAudit.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-audit.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${projectAudit.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-audit.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${projectAudit.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-audit.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="auditNo">Audit no</label>
    <input type="text" id="auditNo" name="auditNo" value="${fn:escapeXml(projectAudit.auditNo)}" />
    <span class="hint"><fmt:message key="hint.audit-no" /></span>
  </div>
  <c:if test="${projectAudit.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-audit.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectAudit.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-audit.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${projectAudit.auditNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-audit.audit-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
