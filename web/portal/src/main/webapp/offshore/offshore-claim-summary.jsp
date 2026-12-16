<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-claim-summary: offshore claim for sanction screening --%>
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
  <c:if test="${offshoreClaim.offshoreRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-claim.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreClaim.quantity gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-claim.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(offshoreClaim.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${offshoreClaim.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-claim.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(offshoreClaim.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${offshoreClaim.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-claim.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreClaim.perilCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreClaim.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreClaim.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-claim.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(offshoreClaim.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(offshoreClaim.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreClaim.priority == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreClaim.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreClaim.grossAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreClaim.grossAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
