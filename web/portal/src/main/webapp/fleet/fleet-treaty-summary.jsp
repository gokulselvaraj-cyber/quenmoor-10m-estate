<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-treaty-summary: fleet treaty for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Treaty" />
</jsp:include>
<div class="qnm-page qnm-fleet-treaty">
  <h1>Fleet Treaty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Treaty no</th>
      <th>Fleet ref</th>
      <th>Priority</th>
      <th>Updated ts</th>
      <th>Status code</th>
      <th>Tax amount</th>
      <th>Cargo class</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetTreatyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.treatyNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(fleetTreaty.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${fleetTreaty.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-treaty.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${fleetTreaty.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-treaty.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetTreaty.treatyNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-treaty.treaty-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetTreaty.statusCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetTreaty.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(fleetTreaty.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${fleetTreaty.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-treaty.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetTreaty.fleetRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-treaty.fleet-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetTreaty.priority gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-treaty.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(fleetTreaty.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${fleetTreaty.treatyNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-treaty.treaty-no.notice" />
    </div>
  </c:if>
  <c:if test="${fleetTreaty.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-treaty.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${fleetTreaty.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-treaty.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetTreaty.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-treaty.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetTreaty.fleetRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetTreaty.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(fleetTreaty.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(fleetTreaty.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetTreaty.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(fleetTreaty.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyNo">Treaty no</label>
    <input type="text" id="treatyNo" name="treatyNo" value="${fn:escapeXml(fleetTreaty.treatyNo)}" />
    <span class="hint"><fmt:message key="hint.treaty-no" /></span>
  </div>
  <c:if test="${fleetTreaty.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-treaty.priority.notice" />
    </div>
  </c:if>
  <c:if test="${fleetTreaty.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-treaty.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(fleetTreaty.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${fleetTreaty.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-treaty.remarks.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
