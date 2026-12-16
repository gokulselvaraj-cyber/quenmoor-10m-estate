<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-claim-edit: offshore claim ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Claim" />
</jsp:include>
<div class="qnm-page qnm-offshore-claim">
  <h1>Offshore Claim</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Claim no</th>
      <th>Offshore ref</th>
      <th>Vessel name</th>
      <th>Status code</th>
      <th>Surveyor ref</th>
      <th>Priority</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreClaimList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.claimNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreClaim.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-claim.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreClaim.claimNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreClaim.claimNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreClaim.statusCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreClaim.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreClaim.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-claim.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreClaim.claimNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreClaim.claimNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreClaim.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-claim.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(offshoreClaim.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${offshoreClaim.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-claim.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(offshoreClaim.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(offshoreClaim.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${offshoreClaim.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-claim.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreClaim.ratePct == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreClaim.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(offshoreClaim.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${offshoreClaim.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-claim.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreClaim.claimNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-claim.claim-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreClaim.offshoreRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreClaim.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreClaim.perilCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreClaim.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreClaim.ratePct == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreClaim.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreClaim.offshoreRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-claim.offshore-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreClaim.surveyorRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreClaim.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreClaim.quantity == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreClaim.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(offshoreClaim.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(offshoreClaim.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
