<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- claim-intake: broker claim for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Claim" />
</jsp:include>
<div class="qnm-page qnm-broker-claim">
  <h1>Broker Claim</h1>
  <form method="post" action="${pageContext.request.contextPath}/claims/intake" class="qnm-form" id="intakeForm">
    <input type="hidden" name="_csrf" value="${sessionScope.csrfToken}" />
    <label for="claimNo">Claim number</label>
    <input type="text" id="claimNo" name="claimNo" maxlength="12" required value="${fn:escapeXml(param.claimNo)}" />
    <label for="policyNo">Policy number</label>
    <input type="text" id="policyNo" name="policyNo" maxlength="16" required />
    <label for="claimedAmount">Claimed amount</label>
    <input type="number" step="0.01" id="claimedAmount" name="claimedAmount" required />
    <c:if test="${not empty requestScope.errors}">
      <ul class="qnm-errors">
        <c:forEach var="err" items="${requestScope.errors}"><li><c:out value="${err}" /></li></c:forEach>
      </ul>
    </c:if>
    <button type="submit">Submit claim</button>
  </form>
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
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(brokerClaim.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${brokerClaim.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-claim.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${brokerClaim.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-claim.deductible-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
