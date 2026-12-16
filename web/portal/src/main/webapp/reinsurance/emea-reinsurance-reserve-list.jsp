<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-reinsurance-reserve-list: emea reinsurance reserve ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Reinsurance Reserve" />
</jsp:include>
<div class="qnm-page qnm-emea-reinsurance-reserve">
  <h1>Emea Reinsurance Reserve</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reserve no</th>
      <th>Reinsurance ref</th>
      <th>Contact email</th>
      <th>Gross amount</th>
      <th>Priority</th>
      <th>Cargo class</th>
      <th>Gross weight kg</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaReinsuranceReserveList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reserveNo}" /></td>
          <td><c:out value="${row.reinsuranceRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaReinsuranceReserve.priority gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-reserve.priority.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceReserve.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-reserve.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceReserve.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-reserve.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceReserve.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-reserve.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaReinsuranceReserve.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${emeaReinsuranceReserve.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-reserve.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reinsuranceRef">Reinsurance ref</label>
    <input type="text" id="reinsuranceRef" name="reinsuranceRef" value="${fn:escapeXml(emeaReinsuranceReserve.reinsuranceRef)}" />
    <span class="hint"><fmt:message key="hint.reinsurance-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaReinsuranceReserve.vesselName == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceReserve.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceReserve.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-reserve.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceReserve.reinsuranceRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-reserve.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceReserve.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-reserve.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaReinsuranceReserve.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaReinsuranceReserve.priority == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceReserve.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceReserve.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-reserve.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceReserve.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-reserve.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaReinsuranceReserve.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${emeaReinsuranceReserve.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-reserve.priority.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceReserve.reserveNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-reserve.reserve-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceReserve.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-reserve.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceReserve.grossWeightKg == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceReserve.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceReserve.reinsuranceRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-reserve.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceReserve.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-reserve.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceReserve.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-reserve.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceReserve.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-reserve.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceReserve.grossAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceReserve.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceReserve.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-reserve.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceReserve.reinsuranceRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-reserve.reinsurance-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceReserve.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-reserve.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceReserve.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-reserve.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceReserve.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-reinsurance-reserve.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceReserve.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-reserve.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaReinsuranceReserve.grossWeightKg == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaReinsuranceReserve.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaReinsuranceReserve.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-reserve.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaReinsuranceReserve.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${emeaReinsuranceReserve.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-reserve.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceReserve.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-reserve.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceReserve.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-reserve.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaReinsuranceReserve.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${emeaReinsuranceReserve.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-reserve.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceReserve.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-reinsurance-reserve.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaReinsuranceReserve.reserveNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-reinsurance-reserve.reserve-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
