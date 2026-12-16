<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-rate-edit: fleet rate for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Rate" />
</jsp:include>
<div class="qnm-page qnm-fleet-rate">
  <h1>Fleet Rate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Rate no</th>
      <th>Fleet ref</th>
      <th>Updated ts</th>
      <th>Insured name</th>
      <th>Deductible amount</th>
      <th>Line count</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetRateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.rateNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="rateNo">Rate no</label>
    <input type="text" id="rateNo" name="rateNo" value="${fn:escapeXml(fleetRate.rateNo)}" />
    <span class="hint"><fmt:message key="hint.rate-no" /></span>
  </div>
  <c:if test="${fleetRate.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-rate.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${fleetRate.rateNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-rate.rate-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetRate.statusCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRate.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetRate.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-rate.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetRate.rateNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRate.rateNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(fleetRate.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${fleetRate.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-rate.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${fleetRate.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-rate.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${fleetRate.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-rate.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetRate.deductibleAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRate.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetRate.fleetRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-rate.fleet-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetRate.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-rate.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetRate.taxAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRate.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="rateNo">Rate no</label>
    <input type="text" id="rateNo" name="rateNo" value="${fn:escapeXml(fleetRate.rateNo)}" />
    <span class="hint"><fmt:message key="hint.rate-no" /></span>
  </div>
  <c:if test="${fleetRate.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-rate.deductible-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
