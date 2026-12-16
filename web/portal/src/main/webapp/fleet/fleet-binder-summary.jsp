<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-binder-summary: fleet binder ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Binder" />
</jsp:include>
<div class="qnm-page qnm-fleet-binder">
  <h1>Fleet Binder</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Binder no</th>
      <th>Fleet ref</th>
      <th>Quantity</th>
      <th>Settlement date</th>
      <th>Sum insured</th>
      <th>Broker ref</th>
      <th>Line count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetBinderList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.binderNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${fleetBinder.deductibleAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetBinder.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetBinder.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-binder.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetBinder.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-binder.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${fleetBinder.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-binder.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetBinder.deductibleAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetBinder.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetBinder.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-binder.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(fleetBinder.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${fleetBinder.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-binder.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetBinder.brokerRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetBinder.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetBinder.brokerRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetBinder.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(fleetBinder.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
