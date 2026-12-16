<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-claim-edit: transit claim after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Claim" />
</jsp:include>
<div class="qnm-page qnm-transit-claim">
  <h1>Transit Claim</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Claim no</th>
      <th>Transit ref</th>
      <th>Gross weight kg</th>
      <th>Net amount</th>
      <th>Broker ref</th>
      <th>Deductible amount</th>
      <th>Port of discharge</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitClaimList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.claimNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(transitClaim.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${transitClaim.claimNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-claim.claim-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitClaim.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-claim.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${transitClaim.transitRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-claim.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitClaim.brokerRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitClaim.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitClaim.claimNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-claim.claim-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(transitClaim.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${transitClaim.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-claim.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${transitClaim.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-claim.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitClaim.transitRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitClaim.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitClaim.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-claim.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitClaim.claimNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitClaim.claimNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="claimNo">Claim no</label>
    <input type="text" id="claimNo" name="claimNo" value="${fn:escapeXml(transitClaim.claimNo)}" />
    <span class="hint"><fmt:message key="hint.claim-no" /></span>
  </div>
  <c:choose>
    <c:when test="${transitClaim.portOfDischarge == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitClaim.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
