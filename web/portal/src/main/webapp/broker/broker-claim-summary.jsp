<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-claim-summary: broker claim ahead of the audit cut-off --%>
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
  <c:if test="${brokerClaim.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-claim.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerClaim.vesselName == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerClaim.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerClaim.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-claim.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-claim.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-claim.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-claim.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-claim.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-claim.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerClaim.grossAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerClaim.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerClaim.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-claim.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-claim.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(brokerClaim.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(brokerClaim.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${brokerClaim.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-claim.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-claim.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-claim.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-claim.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="claimNo">Claim no</label>
    <input type="text" id="claimNo" name="claimNo" value="${fn:escapeXml(brokerClaim.claimNo)}" />
    <span class="hint"><fmt:message key="hint.claim-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(brokerClaim.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${brokerClaim.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-claim.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-claim.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerClaim.claimNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerClaim.claimNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerClaim.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-claim.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerClaim.sumInsured == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerClaim.sumInsured}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
