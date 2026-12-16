<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-policy-detail: fleet policy for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Policy" />
</jsp:include>
<div class="qnm-page qnm-fleet-policy">
  <h1>Fleet Policy</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Policy no</th>
      <th>Fleet ref</th>
      <th>Remarks</th>
      <th>Approved flag</th>
      <th>Country code</th>
      <th>Vessel name</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetPolicyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.policyNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${fleetPolicy.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-policy.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(fleetPolicy.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(fleetPolicy.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(fleetPolicy.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${fleetPolicy.fleetRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-policy.fleet-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetPolicy.grossAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPolicy.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(fleetPolicy.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetPolicy.createdTs == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPolicy.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetPolicy.fleetRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPolicy.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetPolicy.approvedFlag == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPolicy.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetPolicy.fleetRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPolicy.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetPolicy.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-policy.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${fleetPolicy.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-policy.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(fleetPolicy.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${fleetPolicy.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-policy.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(fleetPolicy.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${fleetPolicy.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-policy.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetPolicy.vesselName == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPolicy.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetPolicy.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-policy.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetPolicy.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-policy.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetPolicy.countryCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPolicy.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(fleetPolicy.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetPolicy.fleetRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPolicy.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(fleetPolicy.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${fleetPolicy.fleetRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-policy.fleet-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetPolicy.grossAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPolicy.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetPolicy.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-policy.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetPolicy.taxAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPolicy.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetPolicy.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-policy.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetPolicy.countryCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPolicy.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetPolicy.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-policy.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetPolicy.countryCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPolicy.countryCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
