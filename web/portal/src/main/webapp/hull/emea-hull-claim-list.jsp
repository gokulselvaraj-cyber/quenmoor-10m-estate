<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-hull-claim-list: emea hull claim for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Hull Claim" />
</jsp:include>
<div class="qnm-page qnm-emea-hull-claim">
  <h1>Emea Hull Claim</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Claim no</th>
      <th>Hull ref</th>
      <th>Created ts</th>
      <th>Settlement date</th>
      <th>Line count</th>
      <th>Created by</th>
      <th>Cancelled flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaHullClaimList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.claimNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaHullClaim.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullClaim.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullClaim.hullRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-claim.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaHullClaim.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${emeaHullClaim.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-claim.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullClaim.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-claim.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullClaim.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-claim.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullClaim.lineCount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullClaim.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullClaim.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-claim.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullClaim.cancelledFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullClaim.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaHullClaim.createdTs == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullClaim.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullClaim.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-claim.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(emeaHullClaim.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(emeaHullClaim.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${emeaHullClaim.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-claim.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullClaim.claimNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullClaim.claimNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullClaim.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-claim.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullClaim.hullRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-claim.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(emeaHullClaim.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${emeaHullClaim.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-claim.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullClaim.cancelledFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullClaim.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullClaim.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-claim.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullClaim.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-claim.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(emeaHullClaim.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${emeaHullClaim.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-claim.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullClaim.createdTs == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullClaim.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="claimNo">Claim no</label>
    <input type="text" id="claimNo" name="claimNo" value="${fn:escapeXml(emeaHullClaim.claimNo)}" />
    <span class="hint"><fmt:message key="hint.claim-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="claimNo">Claim no</label>
    <input type="text" id="claimNo" name="claimNo" value="${fn:escapeXml(emeaHullClaim.claimNo)}" />
    <span class="hint"><fmt:message key="hint.claim-no" /></span>
  </div>
  <c:if test="${emeaHullClaim.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-claim.line-count.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
