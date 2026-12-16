<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-excess-edit: hull excess for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Excess" />
</jsp:include>
<div class="qnm-page qnm-hull-excess">
  <h1>Hull Excess</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Excess no</th>
      <th>Hull ref</th>
      <th>Tax amount</th>
      <th>Cargo class</th>
      <th>Rate pct</th>
      <th>Gross weight kg</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullExcessList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.excessNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullExcess.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-excess.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(hullExcess.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${hullExcess.taxAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullExcess.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullExcess.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullExcess.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullExcess.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-excess.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullExcess.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-excess.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${hullExcess.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-excess.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullExcess.expiryDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullExcess.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(hullExcess.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${hullExcess.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-excess.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${hullExcess.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-excess.updated-ts.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
