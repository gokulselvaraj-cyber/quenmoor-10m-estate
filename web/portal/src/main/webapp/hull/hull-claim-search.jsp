<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-claim-search: hull claim for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Claim" />
</jsp:include>
<div class="qnm-page qnm-hull-claim">
  <h1>Hull Claim</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Claim no</th>
      <th>Hull ref</th>
      <th>Peril code</th>
      <th>Contact email</th>
      <th>Priority</th>
      <th>Line count</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullClaimList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.claimNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullClaim.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-claim.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${hullClaim.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-claim.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(hullClaim.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${hullClaim.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-claim.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullClaim.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-claim.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullClaim.currencyCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullClaim.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullClaim.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-claim.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullClaim.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-claim.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${hullClaim.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-claim.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${hullClaim.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-claim.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullClaim.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-claim.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(hullClaim.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${hullClaim.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-claim.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullClaim.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-claim.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullClaim.createdTs == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullClaim.createdTs}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
