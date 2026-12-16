<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-carrier-summary: inland carrier after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Carrier" />
</jsp:include>
<div class="qnm-page qnm-inland-carrier">
  <h1>Inland Carrier</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Carrier no</th>
      <th>Inland ref</th>
      <th>Gross weight kg</th>
      <th>Priority</th>
      <th>Voyage ref</th>
      <th>Contact email</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandCarrierList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.carrierNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${inlandCarrier.voyageRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCarrier.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(inlandCarrier.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${inlandCarrier.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-carrier.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCarrier.updatedTs == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCarrier.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCarrier.carrierNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-carrier.carrier-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCarrier.containerCount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCarrier.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandCarrier.cancelledFlag == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCarrier.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCarrier.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-carrier.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCarrier.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCarrier.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCarrier.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-carrier.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCarrier.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-carrier.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCarrier.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-carrier.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCarrier.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-carrier.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(inlandCarrier.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(inlandCarrier.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandCarrier.statusCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCarrier.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(inlandCarrier.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(inlandCarrier.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
