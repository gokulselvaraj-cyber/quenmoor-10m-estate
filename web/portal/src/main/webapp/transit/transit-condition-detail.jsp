<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-condition-detail: transit condition once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Condition" />
</jsp:include>
<div class="qnm-page qnm-transit-condition">
  <h1>Transit Condition</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Condition no</th>
      <th>Transit ref</th>
      <th>Expiry date</th>
      <th>Priority</th>
      <th>Status code</th>
      <th>Country code</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitConditionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.conditionNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitCondition.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-condition.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitCondition.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-condition.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(transitCondition.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${transitCondition.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-condition.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitCondition.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-condition.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitCondition.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-condition.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitCondition.transitRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-condition.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitCondition.taxAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCondition.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitCondition.conditionNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCondition.conditionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitCondition.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-condition.updated-ts.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
