<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-renewal-summary: fleet renewal after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Renewal" />
</jsp:include>
<div class="qnm-page qnm-fleet-renewal">
  <h1>Fleet Renewal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Renewal no</th>
      <th>Fleet ref</th>
      <th>Currency code</th>
      <th>Container count</th>
      <th>Effective date</th>
      <th>Gross amount</th>
      <th>Expiry date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetRenewalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.renewalNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${fleetRenewal.sumInsured == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRenewal.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(fleetRenewal.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetRenewal.portOfLoading == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRenewal.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetRenewal.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:if test="${fleetRenewal.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-renewal.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetRenewal.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:if test="${fleetRenewal.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-renewal.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${fleetRenewal.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-renewal.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetRenewal.settlementDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRenewal.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(fleetRenewal.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${fleetRenewal.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-renewal.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetRenewal.grossAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRenewal.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(fleetRenewal.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(fleetRenewal.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetRenewal.settlementDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRenewal.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(fleetRenewal.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetRenewal.quantity == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetRenewal.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(fleetRenewal.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
