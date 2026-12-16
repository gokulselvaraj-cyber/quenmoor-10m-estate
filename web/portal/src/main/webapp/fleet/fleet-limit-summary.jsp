<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-limit-summary: fleet limit for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Limit" />
</jsp:include>
<div class="qnm-page qnm-fleet-limit">
  <h1>Fleet Limit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Limit no</th>
      <th>Fleet ref</th>
      <th>Cargo class</th>
      <th>Insured name</th>
      <th>Treaty ref</th>
      <th>Settlement date</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetLimitList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.limitNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${fleetLimit.cargoClass == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLimit.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetLimit.insuredName == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLimit.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetLimit.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-limit.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetLimit.fleetRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-limit.fleet-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetLimit.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-limit.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetLimit.limitNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLimit.limitNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetLimit.treatyRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLimit.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetLimit.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-limit.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(fleetLimit.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${fleetLimit.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-limit.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(fleetLimit.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetLimit.limitNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLimit.limitNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(fleetLimit.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(fleetLimit.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetLimit.limitNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLimit.limitNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetLimit.countryCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLimit.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetLimit.fleetRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-limit.fleet-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(fleetLimit.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetLimit.quantity == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLimit.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetLimit.portOfDischarge == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLimit.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetLimit.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-limit.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetLimit.treatyRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLimit.treatyRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
