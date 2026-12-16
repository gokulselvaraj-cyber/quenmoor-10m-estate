<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-claim-search: marine claim for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Claim" />
</jsp:include>
<div class="qnm-page qnm-marine-claim">
  <h1>Marine Claim</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Claim no</th>
      <th>Marine ref</th>
      <th>Remarks</th>
      <th>Container count</th>
      <th>Currency code</th>
      <th>Gross weight kg</th>
      <th>Priority</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineClaimList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.claimNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.priority}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineClaim.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="claimNo">Claim no</label>
    <input type="text" id="claimNo" name="claimNo" value="${fn:escapeXml(marineClaim.claimNo)}" />
    <span class="hint"><fmt:message key="hint.claim-no" /></span>
  </div>
  <c:if test="${marineClaim.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-claim.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineClaim.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${marineClaim.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-claim.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${marineClaim.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-claim.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${marineClaim.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-claim.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineClaim.marineRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineClaim.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineClaim.claimNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-claim.claim-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
