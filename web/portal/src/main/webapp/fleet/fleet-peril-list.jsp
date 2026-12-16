<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-peril-list: fleet peril for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Peril" />
</jsp:include>
<div class="qnm-page qnm-fleet-peril">
  <h1>Fleet Peril</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Peril no</th>
      <th>Fleet ref</th>
      <th>Insured name</th>
      <th>Peril code</th>
      <th>Tax amount</th>
      <th>Approved flag</th>
      <th>Sum insured</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetPerilList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.perilNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(fleetPeril.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${fleetPeril.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-peril.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetPeril.fleetRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-peril.fleet-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(fleetPeril.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(fleetPeril.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetPeril.remarks == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPeril.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetPeril.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-peril.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetPeril.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-peril.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(fleetPeril.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetPeril.perilNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPeril.perilNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetPeril.perilNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-peril.peril-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetPeril.perilNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPeril.perilNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetPeril.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-peril.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${fleetPeril.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-peril.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(fleetPeril.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${fleetPeril.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-peril.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetPeril.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-peril.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetPeril.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-peril.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetPeril.taxAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPeril.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(fleetPeril.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${fleetPeril.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-peril.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(fleetPeril.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(fleetPeril.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetPeril.sumInsured == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetPeril.sumInsured}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
