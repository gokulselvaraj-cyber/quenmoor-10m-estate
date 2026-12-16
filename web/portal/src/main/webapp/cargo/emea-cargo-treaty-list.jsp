<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-cargo-treaty-list: emea cargo treaty when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Cargo Treaty" />
</jsp:include>
<div class="qnm-page qnm-emea-cargo-treaty">
  <h1>Emea Cargo Treaty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Treaty no</th>
      <th>Cargo ref</th>
      <th>Gross weight kg</th>
      <th>Port of discharge</th>
      <th>Net amount</th>
      <th>Updated ts</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaCargoTreatyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.treatyNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaCargoTreaty.surveyorRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoTreaty.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaCargoTreaty.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${emeaCargoTreaty.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-treaty.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoTreaty.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-treaty.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoTreaty.grossWeightKg == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoTreaty.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaCargoTreaty.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${emeaCargoTreaty.cargoRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-treaty.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoTreaty.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-treaty.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoTreaty.treatyNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-treaty.treaty-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoTreaty.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-treaty.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoTreaty.updatedTs == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoTreaty.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoTreaty.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-treaty.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoTreaty.grossAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoTreaty.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoTreaty.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-treaty.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoTreaty.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-treaty.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoTreaty.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-treaty.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoTreaty.treatyNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-treaty.treaty-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoTreaty.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-treaty.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoTreaty.cargoRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-treaty.cargo-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoTreaty.surveyorRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoTreaty.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoTreaty.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-treaty.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoTreaty.netAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoTreaty.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaCargoTreaty.treatyNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoTreaty.treatyNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
