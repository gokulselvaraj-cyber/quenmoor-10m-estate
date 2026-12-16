<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-limit-list: transit limit when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Limit" />
</jsp:include>
<div class="qnm-page qnm-transit-limit">
  <h1>Transit Limit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Limit no</th>
      <th>Transit ref</th>
      <th>Settlement date</th>
      <th>Sum insured</th>
      <th>Treaty ref</th>
      <th>Quantity</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitLimitList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.limitNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitLimit.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-limit.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${transitLimit.limitNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-limit.limit-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitLimit.quantity == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLimit.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitLimit.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-limit.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(transitLimit.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${transitLimit.quantity == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLimit.quantity}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
