<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-salvage-search: inland salvage for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Salvage" />
</jsp:include>
<div class="qnm-page qnm-inland-salvage">
  <h1>Inland Salvage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Salvage no</th>
      <th>Inland ref</th>
      <th>Status code</th>
      <th>Gross weight kg</th>
      <th>Insured name</th>
      <th>Approved flag</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandSalvageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.salvageNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandSalvage.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-salvage.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandSalvage.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSalvage.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="salvageNo">Salvage no</label>
    <input type="text" id="salvageNo" name="salvageNo" value="${fn:escapeXml(inlandSalvage.salvageNo)}" />
    <span class="hint"><fmt:message key="hint.salvage-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(inlandSalvage.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${inlandSalvage.salvageNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-salvage.salvage-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(inlandSalvage.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${inlandSalvage.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-salvage.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(inlandSalvage.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(inlandSalvage.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(inlandSalvage.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(inlandSalvage.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${inlandSalvage.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-salvage.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandSalvage.salvageNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-salvage.salvage-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandSalvage.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-salvage.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandSalvage.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-salvage.status-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
