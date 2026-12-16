<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-storage-vessel-list: emea storage vessel for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Storage Vessel" />
</jsp:include>
<div class="qnm-page qnm-emea-storage-vessel">
  <h1>Emea Storage Vessel</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Vessel no</th>
      <th>Storage ref</th>
      <th>Gross weight kg</th>
      <th>Created by</th>
      <th>Peril code</th>
      <th>Currency code</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaStorageVesselList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.vesselNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaStorageVessel.statusCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageVessel.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselNo">Vessel no</label>
    <input type="text" id="vesselNo" name="vesselNo" value="${fn:escapeXml(emeaStorageVessel.vesselNo)}" />
    <span class="hint"><fmt:message key="hint.vessel-no" /></span>
  </div>
  <c:if test="${emeaStorageVessel.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-vessel.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageVessel.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-vessel.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageVessel.storageRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageVessel.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaStorageVessel.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaStorageVessel.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaStorageVessel.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${emeaStorageVessel.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-vessel.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageVessel.reserveAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageVessel.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaStorageVessel.createdBy == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageVessel.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageVessel.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-vessel.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(emeaStorageVessel.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${emeaStorageVessel.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-vessel.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaStorageVessel.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${emeaStorageVessel.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-vessel.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageVessel.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-vessel.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(emeaStorageVessel.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaStorageVessel.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${emeaStorageVessel.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-vessel.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageVessel.storageRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageVessel.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageVessel.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-vessel.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaStorageVessel.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaStorageVessel.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageVessel.statusCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageVessel.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaStorageVessel.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
