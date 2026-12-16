<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-renewal-detail: project renewal before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Renewal" />
</jsp:include>
<div class="qnm-page qnm-project-renewal">
  <h1>Project Renewal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Renewal no</th>
      <th>Project ref</th>
      <th>Approved flag</th>
      <th>Gross weight kg</th>
      <th>Container count</th>
      <th>Status code</th>
      <th>Reserve amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectRenewalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.renewalNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${projectRenewal.grossWeightKg == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRenewal.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRenewal.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-renewal.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(projectRenewal.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${projectRenewal.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-renewal.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(projectRenewal.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${projectRenewal.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-renewal.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(projectRenewal.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${projectRenewal.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-renewal.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRenewal.statusCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRenewal.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRenewal.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-renewal.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${projectRenewal.renewalNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-renewal.renewal-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRenewal.statusCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRenewal.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectRenewal.projectRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRenewal.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectRenewal.createdTs == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRenewal.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRenewal.renewalNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-renewal.renewal-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectRenewal.projectRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-renewal.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectRenewal.approvedFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-renewal.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${projectRenewal.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-renewal.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(projectRenewal.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
