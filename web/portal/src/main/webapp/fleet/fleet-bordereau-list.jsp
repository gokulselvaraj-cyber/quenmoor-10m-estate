<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-bordereau-list: fleet bordereau for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Fleet Bordereau" />
</jsp:include>
<div class="qnm-page qnm-fleet-bordereau">
  <h1>Fleet Bordereau</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Bordereau no</th>
      <th>Fleet ref</th>
      <th>Peril code</th>
      <th>Contact email</th>
      <th>Priority</th>
      <th>Gross weight kg</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${fleetBordereauList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.bordereauNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(fleetBordereau.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(fleetBordereau.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(fleetBordereau.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${fleetBordereau.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-bordereau.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${fleetBordereau.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-bordereau.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${fleetBordereau.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-bordereau.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${fleetBordereau.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-bordereau.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(fleetBordereau.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetBordereau.statusCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetBordereau.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetBordereau.priority == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetBordereau.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetBordereau.quantity gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-bordereau.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(fleetBordereau.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(fleetBordereau.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetBordereau.containerCount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetBordereau.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(fleetBordereau.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetBordereau.statusCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetBordereau.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetBordereau.updatedTs == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetBordereau.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetBordereau.netAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetBordereau.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetBordereau.bordereauNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetBordereau.bordereauNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
