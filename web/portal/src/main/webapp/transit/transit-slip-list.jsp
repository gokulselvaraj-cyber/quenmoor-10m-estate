<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-slip-list: transit slip for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Slip" />
</jsp:include>
<div class="qnm-page qnm-transit-slip">
  <h1>Transit Slip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Slip no</th>
      <th>Transit ref</th>
      <th>Effective date</th>
      <th>Settlement date</th>
      <th>Expiry date</th>
      <th>Sum insured</th>
      <th>Remarks</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitSlipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.slipNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.remarks}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitSlip.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-slip.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitSlip.slipNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-slip.slip-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitSlip.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-slip.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(transitSlip.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(transitSlip.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitSlip.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitSlip.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-slip.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitSlip.transitRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitSlip.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitSlip.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-slip.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitSlip.surveyorRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitSlip.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitSlip.slipNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-slip.slip-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitSlip.slipNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitSlip.slipNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
