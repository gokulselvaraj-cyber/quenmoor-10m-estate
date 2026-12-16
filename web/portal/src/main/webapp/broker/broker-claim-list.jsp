<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-claim-list: broker claim for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Claim" />
</jsp:include>
<div class="qnm-page qnm-broker-claim">
  <h1>Broker Claim</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Claim no</th>
      <th>Broker ref</th>
      <th>Status code</th>
      <th>Sum insured</th>
      <th>Gross amount</th>
      <th>Voyage ref</th>
      <th>Priority</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerClaimList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.claimNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerClaim.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(brokerClaim.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(brokerClaim.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${brokerClaim.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-claim.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(brokerClaim.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${brokerClaim.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-claim.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-claim.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-claim.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-claim.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerClaim.priority == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerClaim.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerClaim.createdBy == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerClaim.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerClaim.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-claim.peril-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
