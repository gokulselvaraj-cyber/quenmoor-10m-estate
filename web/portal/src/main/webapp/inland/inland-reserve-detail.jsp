<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-reserve-detail: inland reserve when the surveyor report arrives --%>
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
    <c:when test="${inlandReserve.treatyRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReserve.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandReserve.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-reserve.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandReserve.cancelledFlag == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReserve.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandReserve.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-reserve.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(inlandReserve.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandReserve.priority == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReserve.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(inlandReserve.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${inlandReserve.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reserve.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReserve.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reserve.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandReserve.updatedTs == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReserve.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandReserve.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reserve.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReserve.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-reserve.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandReserve.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandReserve.reserveNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReserve.reserveNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandReserve.sumInsured == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReserve.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandReserve.reserveNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reserve.reserve-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReserve.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-reserve.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReserve.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reserve.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReserve.reserveNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-reserve.reserve-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReserve.reserveNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-reserve.reserve-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandReserve.updatedTs == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReserve.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandReserve.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-reserve.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReserve.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-reserve.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(inlandReserve.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(inlandReserve.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
