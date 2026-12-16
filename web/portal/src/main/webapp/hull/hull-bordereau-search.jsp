<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-bordereau-search: hull bordereau when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Bordereau" />
</jsp:include>
<div class="qnm-page qnm-hull-bordereau">
  <h1>Hull Bordereau</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Bordereau no</th>
      <th>Hull ref</th>
      <th>Quantity</th>
      <th>Country code</th>
      <th>Cancelled flag</th>
      <th>Contact email</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullBordereauList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.bordereauNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(hullBordereau.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(hullBordereau.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(hullBordereau.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullBordereau.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${hullBordereau.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-bordereau.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullBordereau.hullRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullBordereau.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="bordereauNo">Bordereau no</label>
    <input type="text" id="bordereauNo" name="bordereauNo" value="${fn:escapeXml(hullBordereau.bordereauNo)}" />
    <span class="hint"><fmt:message key="hint.bordereau-no" /></span>
  </div>
  <c:if test="${hullBordereau.bordereauNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(hullBordereau.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${hullBordereau.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-bordereau.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullBordereau.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-bordereau.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullBordereau.countryCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullBordereau.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullBordereau.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:if test="${hullBordereau.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-bordereau.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${hullBordereau.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-bordereau.priority.notice" />
    </div>
  </c:if>
  <c:if test="${hullBordereau.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-bordereau.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullBordereau.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-bordereau.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullBordereau.quantity gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-bordereau.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${hullBordereau.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-bordereau.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${hullBordereau.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-bordereau.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullBordereau.bordereauNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullBordereau.bordereauNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullBordereau.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:if test="${hullBordereau.quantity gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-bordereau.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullBordereau.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullBordereau.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(hullBordereau.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(hullBordereau.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${hullBordereau.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-bordereau.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullBordereau.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-bordereau.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(hullBordereau.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullBordereau.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(hullBordereau.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="bordereauNo">Bordereau no</label>
    <input type="text" id="bordereauNo" name="bordereauNo" value="${fn:escapeXml(hullBordereau.bordereauNo)}" />
    <span class="hint"><fmt:message key="hint.bordereau-no" /></span>
  </div>
  <c:if test="${hullBordereau.quantity gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-bordereau.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(hullBordereau.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(hullBordereau.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${hullBordereau.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-bordereau.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullBordereau.contactEmail == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullBordereau.contactEmail}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
