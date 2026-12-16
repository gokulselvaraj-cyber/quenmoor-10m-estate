<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-rate-detail: storage rate when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Rate" />
</jsp:include>
<div class="qnm-page qnm-storage-rate">
  <h1>Storage Rate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Rate no</th>
      <th>Storage ref</th>
      <th>Quantity</th>
      <th>Status code</th>
      <th>Approved flag</th>
      <th>Port of loading</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageRateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.rateNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${storageRate.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-rate.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageRate.quantity == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRate.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageRate.priority == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRate.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageRate.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-rate.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageRate.statusCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRate.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageRate.rateNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-rate.rate-no.notice" />
    </div>
  </c:if>
  <c:if test="${storageRate.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-rate.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(storageRate.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${storageRate.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-rate.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageRate.effectiveDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRate.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageRate.effectiveDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRate.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(storageRate.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(storageRate.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${storageRate.effectiveDate == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRate.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(storageRate.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${storageRate.statusCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRate.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageRate.contactEmail == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRate.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageRate.statusCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRate.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageRate.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-rate.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${storageRate.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-rate.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${storageRate.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-rate.storage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageRate.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRate.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(storageRate.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${storageRate.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-rate.port-of-loading.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
