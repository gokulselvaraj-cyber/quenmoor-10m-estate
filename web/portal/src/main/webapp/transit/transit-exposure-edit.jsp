<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-exposure-edit: transit exposure once the treaty year rolls over --%>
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
  <c:if test="${transitExposure.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-exposure.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitExposure.containerCount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExposure.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitExposure.quantity == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExposure.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(transitExposure.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${transitExposure.quantity == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExposure.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitExposure.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-exposure.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(transitExposure.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${transitExposure.exposureNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitExposure.countryCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExposure.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitExposure.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-exposure.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitExposure.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-exposure.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitExposure.updatedTs == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitExposure.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitExposure.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(transitExposure.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
