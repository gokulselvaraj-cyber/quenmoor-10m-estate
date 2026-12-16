<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-limit-detail: fleet limit after the broker amends the slip --%>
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
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(fleetLimit.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetLimit.quantity == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLimit.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetLimit.quantity == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLimit.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetLimit.settlementDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLimit.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetLimit.quantity gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-limit.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(fleetLimit.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(fleetLimit.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(fleetLimit.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${fleetLimit.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-limit.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetLimit.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-limit.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetLimit.fleetRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLimit.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetLimit.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-limit.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${fleetLimit.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-limit.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetLimit.limitNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLimit.limitNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(fleetLimit.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${fleetLimit.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-limit.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetLimit.limitNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-limit.limit-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetLimit.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-limit.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetLimit.vesselName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLimit.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(fleetLimit.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetLimit.treatyRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLimit.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetLimit.treatyRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetLimit.treatyRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
