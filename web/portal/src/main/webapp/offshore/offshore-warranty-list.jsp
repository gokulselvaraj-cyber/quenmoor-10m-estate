<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-warranty-list: offshore warranty once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Warranty" />
</jsp:include>
<div class="qnm-page qnm-offshore-warranty">
  <h1>Offshore Warranty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Warranty no</th>
      <th>Offshore ref</th>
      <th>Port of loading</th>
      <th>Lien flag</th>
      <th>Remarks</th>
      <th>Voyage ref</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreWarrantyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.warrantyNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreWarranty.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-warranty.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreWarranty.warrantyNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-warranty.warranty-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreWarranty.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-warranty.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreWarranty.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-warranty.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreWarranty.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-warranty.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreWarranty.containerCount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreWarranty.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(offshoreWarranty.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${offshoreWarranty.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-warranty.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreWarranty.contactEmail == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreWarranty.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(offshoreWarranty.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${offshoreWarranty.warrantyNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-warranty.warranty-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreWarranty.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-warranty.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreWarranty.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-warranty.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreWarranty.containerCount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreWarranty.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="warrantyNo">Warranty no</label>
    <input type="text" id="warrantyNo" name="warrantyNo" value="${fn:escapeXml(offshoreWarranty.warrantyNo)}" />
    <span class="hint"><fmt:message key="hint.warranty-no" /></span>
  </div>
  <c:if test="${offshoreWarranty.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-warranty.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreWarranty.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-warranty.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreWarranty.portOfLoading == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreWarranty.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(offshoreWarranty.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreWarranty.voyageRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreWarranty.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreWarranty.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-warranty.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(offshoreWarranty.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(offshoreWarranty.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreWarranty.warrantyNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreWarranty.warrantyNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(offshoreWarranty.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${offshoreWarranty.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-warranty.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(offshoreWarranty.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
