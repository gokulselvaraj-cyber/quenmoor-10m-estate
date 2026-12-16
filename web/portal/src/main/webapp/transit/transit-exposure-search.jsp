<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-exposure-search: transit exposure so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Exposure" />
</jsp:include>
<div class="qnm-page qnm-transit-exposure">
  <h1>Transit Exposure</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exposure no</th>
      <th>Transit ref</th>
      <th>Currency code</th>
      <th>Port of loading</th>
      <th>Container count</th>
      <th>Quantity</th>
      <th>Peril code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitExposureList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exposureNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitExposure.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-exposure.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitExposure.currencyCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExposure.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitExposure.statusCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExposure.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitExposure.transitRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-exposure.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitExposure.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-exposure.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${transitExposure.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-exposure.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitExposure.quantity == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExposure.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitExposure.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${transitExposure.transitRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-exposure.transit-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitExposure.exposureNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExposure.exposureNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(transitExposure.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${transitExposure.exposureNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitExposure.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-exposure.priority.notice" />
    </div>
  </c:if>
  <c:if test="${transitExposure.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-exposure.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${transitExposure.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-exposure.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitExposure.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitExposure.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(transitExposure.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(transitExposure.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${transitExposure.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-exposure.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitExposure.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${transitExposure.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-exposure.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitExposure.grossWeightKg == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExposure.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitExposure.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-exposure.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitExposure.exposureNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(transitExposure.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${transitExposure.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-exposure.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitExposure.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-exposure.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${transitExposure.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-exposure.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitExposure.transitRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-exposure.transit-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(transitExposure.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${transitExposure.perilCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExposure.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitExposure.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-exposure.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(transitExposure.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${transitExposure.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-exposure.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitExposure.statusCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExposure.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(transitExposure.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
