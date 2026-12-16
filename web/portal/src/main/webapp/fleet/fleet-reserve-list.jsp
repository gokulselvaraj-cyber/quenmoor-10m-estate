<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-reserve-list: fleet reserve for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Reserve" />
</jsp:include>
<div class="qnm-page qnm-fleet-reserve">
  <h1>Fleet Reserve</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reserve no</th>
      <th>Fleet ref</th>
      <th>Created by</th>
      <th>Cancelled flag</th>
      <th>Vessel name</th>
      <th>Remarks</th>
      <th>Gross weight kg</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetReserveList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reserveNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(fleetReserve.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetReserve.grossWeightKg == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetReserve.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetReserve.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-reserve.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${fleetReserve.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-reserve.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetReserve.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-reserve.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(fleetReserve.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${fleetReserve.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-reserve.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetReserve.lienFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetReserve.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetReserve.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-reserve.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${fleetReserve.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-reserve.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetReserve.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-reserve.cancelled-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
