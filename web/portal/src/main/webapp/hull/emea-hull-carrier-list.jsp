<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-hull-carrier-list: emea hull carrier for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Hull Carrier" />
</jsp:include>
<div class="qnm-page qnm-emea-hull-carrier">
  <h1>Emea Hull Carrier</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Carrier no</th>
      <th>Hull ref</th>
      <th>Contact email</th>
      <th>Status code</th>
      <th>Cancelled flag</th>
      <th>Container count</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaHullCarrierList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.carrierNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaHullCarrier.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-carrier.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullCarrier.carrierNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-carrier.carrier-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullCarrier.cancelledFlag == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullCarrier.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaHullCarrier.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${emeaHullCarrier.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-carrier.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(emeaHullCarrier.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${emeaHullCarrier.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-carrier.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullCarrier.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-carrier.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullCarrier.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-carrier.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullCarrier.hullRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-carrier.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullCarrier.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-carrier.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullCarrier.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-carrier.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullCarrier.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-carrier.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(emeaHullCarrier.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
