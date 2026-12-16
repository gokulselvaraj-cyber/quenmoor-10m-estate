<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-claim-edit: broker claim for the quarter-end accrual --%>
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
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(brokerClaim.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${brokerClaim.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-claim.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="claimNo">Claim no</label>
    <input type="text" id="claimNo" name="claimNo" value="${fn:escapeXml(brokerClaim.claimNo)}" />
    <span class="hint"><fmt:message key="hint.claim-no" /></span>
  </div>
  <c:if test="${brokerClaim.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-claim.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-claim.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(brokerClaim.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerClaim.brokerRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerClaim.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerClaim.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-claim.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-claim.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-claim.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(brokerClaim.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(brokerClaim.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerClaim.voyageRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerClaim.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(brokerClaim.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${brokerClaim.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-claim.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-claim.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-claim.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-claim.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(brokerClaim.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(brokerClaim.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${brokerClaim.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-claim.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.priority gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-claim.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerClaim.claimNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerClaim.claimNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerClaim.vesselName == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerClaim.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(brokerClaim.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${brokerClaim.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-claim.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.claimNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-claim.claim-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="claimNo">Claim no</label>
    <input type="text" id="claimNo" name="claimNo" value="${fn:escapeXml(brokerClaim.claimNo)}" />
    <span class="hint"><fmt:message key="hint.claim-no" /></span>
  </div>
  <c:if test="${brokerClaim.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-claim.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-claim.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerClaim.voyageRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerClaim.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerClaim.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-claim.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-claim.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-claim.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(brokerClaim.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(brokerClaim.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${brokerClaim.quantity gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-claim.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.priority gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-claim.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerClaim.claimNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerClaim.claimNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
