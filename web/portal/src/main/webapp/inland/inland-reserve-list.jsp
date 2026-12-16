<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-reserve-list: inland reserve so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Reserve" />
</jsp:include>
<div class="qnm-page qnm-inland-reserve">
  <h1>Inland Reserve</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reserve no</th>
      <th>Inland ref</th>
      <th>Updated ts</th>
      <th>Quantity</th>
      <th>Cancelled flag</th>
      <th>Priority</th>
      <th>Vessel name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandReserveList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reserveNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${inlandReserve.priority == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReserve.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandReserve.reserveNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReserve.reserveNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandReserve.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reserve.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReserve.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reserve.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReserve.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reserve.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReserve.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-reserve.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandReserve.quantity == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReserve.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(inlandReserve.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${inlandReserve.reserveNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reserve.reserve-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(inlandReserve.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${inlandReserve.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-reserve.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(inlandReserve.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(inlandReserve.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${inlandReserve.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-reserve.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReserve.inlandRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-reserve.inland-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandReserve.taxAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReserve.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandReserve.portOfLoading == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReserve.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandReserve.quantity gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-reserve.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(inlandReserve.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(inlandReserve.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${inlandReserve.priority gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reserve.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(inlandReserve.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(inlandReserve.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(inlandReserve.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${inlandReserve.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reserve.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReserve.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reserve.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandReserve.reserveNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReserve.reserveNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandReserve.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-reserve.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReserve.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-reserve.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(inlandReserve.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(inlandReserve.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandReserve.expiryDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReserve.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandReserve.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${inlandReserve.quantity gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-reserve.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReserve.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reserve.tax-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(inlandReserve.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${inlandReserve.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-reserve.status-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
