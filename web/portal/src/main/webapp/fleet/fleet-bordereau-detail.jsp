<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- fleet-bordereau-detail: fleet bordereau for the quarter-end accrual --%>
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
  <c:if test="${fleetBordereau.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-bordereau.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${fleetBordereau.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-bordereau.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${fleetBordereau.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-bordereau.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${fleetBordereau.bordereauNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetBordereau.netAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetBordereau.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetBordereau.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-bordereau.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${fleetBordereau.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-bordereau.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${fleetBordereau.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-bordereau.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${fleetBordereau.portOfDischarge == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetBordereau.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(fleetBordereau.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(fleetBordereau.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${fleetBordereau.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-bordereau.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${fleetBordereau.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="fleet-bordereau.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${fleetBordereau.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="fleet-bordereau.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(fleetBordereau.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(fleetBordereau.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetBordereau.voyageRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetBordereau.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(fleetBordereau.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${fleetBordereau.bordereauNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetBordereau.bordereauNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${fleetBordereau.contactEmail == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${fleetBordereau.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${fleetBordereau.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-bordereau.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(fleetBordereau.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${fleetBordereau.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="fleet-bordereau.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(fleetBordereau.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
