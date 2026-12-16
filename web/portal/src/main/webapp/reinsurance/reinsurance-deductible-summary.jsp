<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- reinsurance-deductible-summary: reinsurance deductible for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Reinsurance Deductible" />
</jsp:include>
<div class="qnm-page qnm-reinsurance-deductible">
  <h1>Reinsurance Deductible</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Deductible no</th>
      <th>Reinsurance ref</th>
      <th>Peril code</th>
      <th>Container count</th>
      <th>Deductible amount</th>
      <th>Country code</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${reinsuranceDeductibleList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.deductibleNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${reinsuranceDeductible.deductibleNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDeductible.deductibleNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${reinsuranceDeductible.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-deductible.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceDeductible.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-deductible.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceDeductible.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-deductible.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceDeductible.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="reinsurance-deductible.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${reinsuranceDeductible.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-deductible.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceDeductible.ratePct == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDeductible.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(reinsuranceDeductible.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${reinsuranceDeductible.quantity gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="reinsurance-deductible.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${reinsuranceDeductible.netAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${reinsuranceDeductible.netAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
