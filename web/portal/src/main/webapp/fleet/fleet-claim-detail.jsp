<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-claim-detail: fleet claim for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Claim" />
</jsp:include>
<div class="qnm-page qnm-fleet-claim">
  <h1>Fleet Claim</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Claim no</th>
      <th>Fleet ref</th>
      <th>Line count</th>
      <th>Voyage ref</th>
      <th>Container count</th>
      <th>Reserve amount</th>
      <th>Remarks</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetClaimList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.claimNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.remarks}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${fleetClaim.claimNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-claim.claim-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetClaim.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-claim.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetClaim.lineCount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetClaim.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(fleetClaim.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(fleetClaim.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetClaim.voyageRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetClaim.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetClaim.lineCount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetClaim.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetClaim.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-claim.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetClaim.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-claim.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(fleetClaim.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${fleetClaim.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-claim.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetClaim.settlementDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetClaim.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(fleetClaim.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetClaim.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:if test="${fleetClaim.fleetRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-claim.fleet-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetClaim.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetClaim.voyageRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetClaim.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetClaim.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-claim.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetClaim.fleetRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-claim.fleet-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetClaim.voyageRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetClaim.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetClaim.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-claim.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetClaim.voyageRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetClaim.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(fleetClaim.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${fleetClaim.fleetRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-claim.fleet-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetClaim.containerCount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetClaim.containerCount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
