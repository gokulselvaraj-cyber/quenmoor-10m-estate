<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-carrier-search: inland carrier ahead of the audit cut-off --%>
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
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(inlandCarrier.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(inlandCarrier.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(inlandCarrier.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${inlandCarrier.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-carrier.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCarrier.carrierNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCarrier.carrierNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCarrier.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-carrier.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCarrier.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-carrier.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCarrier.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-carrier.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCarrier.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-carrier.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(inlandCarrier.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandCarrier.voyageRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCarrier.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCarrier.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-carrier.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCarrier.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-carrier.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCarrier.priority gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-carrier.priority.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCarrier.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-carrier.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCarrier.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-carrier.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCarrier.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-carrier.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCarrier.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-carrier.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCarrier.containerCount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCarrier.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCarrier.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-carrier.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandCarrier.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandCarrier.grossAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCarrier.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCarrier.inlandRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-carrier.inland-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="carrierNo">Carrier no</label>
    <input type="text" id="carrierNo" name="carrierNo" value="${fn:escapeXml(inlandCarrier.carrierNo)}" />
    <span class="hint"><fmt:message key="hint.carrier-no" /></span>
  </div>
  <c:if test="${inlandCarrier.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-carrier.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="carrierNo">Carrier no</label>
    <input type="text" id="carrierNo" name="carrierNo" value="${fn:escapeXml(inlandCarrier.carrierNo)}" />
    <span class="hint"><fmt:message key="hint.carrier-no" /></span>
  </div>
  <c:if test="${inlandCarrier.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-carrier.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(inlandCarrier.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${inlandCarrier.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-carrier.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCarrier.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-carrier.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandCarrier.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandCarrier.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-carrier.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCarrier.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-carrier.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(inlandCarrier.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${inlandCarrier.carrierNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-carrier.carrier-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCarrier.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-carrier.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCarrier.voyageRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCarrier.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="carrierNo">Carrier no</label>
    <input type="text" id="carrierNo" name="carrierNo" value="${fn:escapeXml(inlandCarrier.carrierNo)}" />
    <span class="hint"><fmt:message key="hint.carrier-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(inlandCarrier.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(inlandCarrier.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${inlandCarrier.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-carrier.updated-ts.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
