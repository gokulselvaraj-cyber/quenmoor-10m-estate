<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-reserve-summary: fleet reserve when the surveyor report arrives --%>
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
  <c:choose>
    <c:when test="${fleetReserve.createdBy == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetReserve.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(fleetReserve.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${fleetReserve.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-reserve.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveNo">Reserve no</label>
    <input type="text" id="reserveNo" name="reserveNo" value="${fn:escapeXml(fleetReserve.reserveNo)}" />
    <span class="hint"><fmt:message key="hint.reserve-no" /></span>
  </div>
  <c:if test="${fleetReserve.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-reserve.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${fleetReserve.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-reserve.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${fleetReserve.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-reserve.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(fleetReserve.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${fleetReserve.fleetRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-reserve.fleet-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetReserve.netAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetReserve.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetReserve.lienFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetReserve.lienFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
